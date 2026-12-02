
//  Copyright 2022-2026 Herb Sutter
//  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
//  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.


//===========================================================================
//  Run-time support of the Damp-specific metafunctions (@law, @result<R>)
//
//  Conventions of the Damp control library (github.com/Wetmelon/damp), not
//  of Cpp2: they live here only because cppfront has no program-defined
//  metafunctions. See the Damp section of source/reflect.h2.
//
//  A runtime written once with @law deploys from a constexpr design as
//  damp::Law<kRes, T> in Damp's three stores. @law makes the runtime a
//  template on a store, the store of its gains:
//
//    Store         Gains                                Law
//    dense         every entry, members                 Law<kRes, T>::Dense
//    masked<L>     the design's nonzeros, members       Law<kRes, T>
//    constants<L>  the design's nonzeros, constants     Law<kRes, T>::Constant
//
//  L is the runtime on the dense store built from the design: its gains
//  give the structure (the entries that are exactly 0) and the constants.
//  A gain's products go through Damp's masked product (sparse_mul), so an
//  exact 0 is no code under any floating-point flags.
//===========================================================================

#ifndef CPP2_CPP2DAMP_H
#define CPP2_CPP2DAMP_H

#include "damp/controllers/law.hpp"
#include "damp/controllers/detail/masked_gains.hpp"

namespace cpp2::damp_law {

//-----------------------------------------------------------------------
//
//  Scalar gains: a gain that is a 1x1 matrix, with the same structure. V is
//  the design's value, a static object: two gains are two types, so each
//  empty one takes no storage under [[no_unique_address]].
//
template<const auto& V>
struct zero_gain
{
    using value_type = ::damp::remove_cvref_t<decltype(V)>;

    constexpr zero_gain() = default;

    //  The design's 0: anything else has no place here
    constexpr explicit zero_gain(value_type v) {
        if (::damp::is_constant_evaluated() && !(::damp::isfinite(v) && v == value_type{0})) {
            ::damp::detail::refuse_initializer_overflow();
        }
    }

    constexpr operator value_type() const { return value_type{0}; }

    //  No term: no multiply and no load, whatever x holds
    friend constexpr auto operator*(zero_gain, value_type) -> value_type { return value_type{0}; }
    friend constexpr auto operator*(value_type, zero_gain) -> value_type { return value_type{0}; }
};

template<const auto& V>
struct constant_gain
{
    using value_type = ::damp::remove_cvref_t<decltype(V)>;
    static constexpr value_type value = V;

    constexpr constant_gain() = default;

    //  The design's value, which the type holds
    constexpr explicit constant_gain(value_type) { }

    constexpr operator value_type() const { return value; }
};

template<typename S>
inline constexpr bool is_zero_gain = false;

template<const auto& V>
inline constexpr bool is_zero_gain<zero_gain<V>> = true;


//-----------------------------------------------------------------------
//
//  Matrix gains: Damp's masked stores. The constant one also takes the
//  design's value it holds, so the runtime's constructor from the design
//  runs unchanged on every store.
//
template<const auto& M>
struct constant_matrix : ::damp::detail::ConstantMasked<M>
{
    constexpr constant_matrix() = default;
    constexpr explicit constant_matrix(::damp::remove_cvref_t<decltype(M)> const&) { }
};


//-----------------------------------------------------------------------
//
//  The stores
//
struct dense
{
    static constexpr bool constant = false;

    template<typename Dense, int I>
    using gain = Dense;
};

//  Gain I of the dense law L: a static object a mask can refer to
template<const auto& L, int I>
inline constexpr auto design_gain = L.template _law_gain<I>();

template<typename Dense, const auto& V>
struct masked_store { using type = ::damp::detail::MaskedOf<V>; };

template<typename Dense, const auto& V>
    requires ::damp::floating_point<Dense>
struct masked_store<Dense, V> { using type = ::damp::conditional_t<V == Dense{0}, zero_gain<V>, Dense>; };

template<typename Dense, const auto& V>
struct constant_store { using type = constant_matrix<V>; };

template<typename Dense, const auto& V>
    requires ::damp::floating_point<Dense>
struct constant_store<Dense, V> { using type = ::damp::conditional_t<V == Dense{0}, zero_gain<V>, constant_gain<V>>; };

template<const auto& L>
struct masked
{
    static constexpr bool constant = false;

    template<typename Dense, int I>
    using gain = typename masked_store<Dense, design_gain<L, I>>::type;
};

template<const auto& L>
struct constants
{
    static constexpr bool constant = true;

    template<typename Dense, int I>
    using gain = typename constant_store<Dense, design_gain<L, I>>::type;
};

//  The type of gain I, whose dense type is Dense, on Store: what @law makes
//  the gain's member (Cpp2 has no 'Store::template gain')
template<typename Store, typename Dense, int I>
using gain = typename Store::template gain<Dense, I>;


//-----------------------------------------------------------------------
//
//  set_gains: whether a store takes a value, and the store of it
//
template<typename S, typename V>
constexpr auto admits(V const& v) -> bool
{
    if constexpr (is_zero_gain<S>) {
        return ::damp::isfinite(v) && v == V{0};
    }
    else if constexpr (::damp::floating_point<S>) {
        return ::damp::isfinite(v);
    }
    else {
        return ::damp::detail::store_admits<S>(v);
    }
}

template<typename S, typename V>
constexpr auto stored(V const& v) -> S
{
    return S(v);
}


//-----------------------------------------------------------------------
//
//  The runtime a design result names (@result<R>), and the design in its
//  scalar: what its Law is built from
//
template<const auto& Res, typename T, typename Store>
using runtime_t = typename ::damp::detail::design_t<Res>::template _law<T, Store>;

template<const auto& Res, typename T>
concept names_runtime = requires { typename runtime_t<Res, T, dense>; };

template<const auto& Res, typename T>
inline constexpr auto design_as = Res.template as<T>();

template<const auto& Res, typename T>
inline constexpr runtime_t<Res, T, dense> design_law{design_as<Res, T>};

}


//-----------------------------------------------------------------------
//
//  damp::Law of a Cpp2 design result that names its runtime
//
//  Initialized at start-up: the runtime on the dense store, which a runtime of
//  the same shape assigned replaces; its ::Constant does not compile.
//
template<const auto& Res, typename T>
    requires cpp2::damp_law::names_runtime<Res, T>
struct damp::Law<Res, T> : cpp2::damp_law::runtime_t<Res, T, cpp2::damp_law::dense>
{
    using Dense    = cpp2::damp_law::runtime_t<Res, T, cpp2::damp_law::dense>;
    using Constant = ::damp::detail::StartUpConstant<Res>;

    constexpr Law() : Dense{Res.template as<T>()} { }

    using Dense::operator=;
};

//  constexpr: the runtime on the design's nonzeros, as members; ::Constant on
//  them as constants of the type; ::Dense on every entry
//
template<const auto& Res, typename T>
    requires (cpp2::damp_law::names_runtime<Res, T> && ::damp::detail::constant_design<Res>)
struct damp::Law<Res, T> : cpp2::damp_law::runtime_t<Res, T, cpp2::damp_law::masked<cpp2::damp_law::design_law<Res, T>>>
{
    using Base     = cpp2::damp_law::runtime_t<Res, T, cpp2::damp_law::masked<cpp2::damp_law::design_law<Res, T>>>;
    using Constant = ::damp::detail::ConstantLaw<cpp2::damp_law::design_as<Res, T>, cpp2::damp_law::runtime_t<Res, T, cpp2::damp_law::constants<cpp2::damp_law::design_law<Res, T>>>>;
    using Dense    = cpp2::damp_law::runtime_t<Res, T, cpp2::damp_law::dense>;

    static_assert(::damp::detail::constant_design_checked<Res>());  // a failed design does not compile: the error names its status

    constexpr Law() : Base{cpp2::damp_law::design_as<Res, T>} { }

    //  Nothing replaces the design's structure: new gains are a set_gains
    template<typename Other>
        requires (!::damp::is_same_v<::damp::remove_cvref_t<Other>, Law>)
    constexpr auto operator=(Other const& other) -> Law& {
        static_assert(sizeof(Other) == 0, "This Law is a constexpr design's, on its nonzeros: retune it with set_gains, which keeps its zeros. A member a redesign assigns, or one that needs a new nonzero, is Law<kRes, T>::Dense law{kRes.as<T>()};");
        static_cast<void>(other);
        return *this;
    }
};

#endif
