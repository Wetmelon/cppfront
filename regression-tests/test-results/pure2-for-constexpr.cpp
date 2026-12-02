
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-for-constexpr.cpp2"

#line 78 "pure2-for-constexpr.cpp2"
class counter;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-for-constexpr.cpp2"

//  for constexpr: the body is instantiated once per value of the range,
//  with the loop parameter a constant expression

#line 5 "pure2-for-constexpr.cpp2"
std::size_t inline constexpr N{ 4 };

//  The value is usable as a template argument
[[nodiscard]] constexpr auto dot(cpp2::impl::in<std::array<double,N>> a, cpp2::impl::in<std::array<double,N>> x) -> double;

#line 16 "pure2-for-constexpr.cpp2"
//  Nested, with the inner bounds from the outer value, and 'if constexpr'
[[nodiscard]] constexpr auto triangle(cpp2::impl::in<std::array<double,N>> x) -> double;

#line 29 "pure2-for-constexpr.cpp2"
//  The parameter has the bounds' common type; '..=' includes the last value,
//  and an empty range is no code
[[nodiscard]] constexpr auto bounds() -> int;

#line 49 "pure2-for-constexpr.cpp2"
//  'continue' goes on with the next value, 'break' stops,
//  and 'next' runs after each value's body unless it broke
[[nodiscard]] constexpr auto jumps() -> int;

#line 68 "pure2-for-constexpr.cpp2"
//  An array whose size is the loop parameter
[[nodiscard]] constexpr auto sizes() -> std::size_t;
#line 8 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto dot(cpp2::impl::in<std::array<double,N>> a, cpp2::impl::in<std::array<double,N>> x) -> double{
    auto s {0.0}; 
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T i>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        s += std::get<i>(a) * std::get<i>(x);
    }; (cpp2_body.template operator()<cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(N)>, N>{});
    return s; 
}
#line 17 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto triangle(cpp2::impl::in<std::array<double,N>> x) -> double{
    auto s {0.0}; 
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T j>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        [&]<typename cpp2_T_1, cpp2_T_1... cpp2_I_1>(std::integer_sequence<cpp2_T_1, cpp2_I_1...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body_1 = [&]<cpp2_T_1 k>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
            if constexpr (k != 2) {
                s += std::get<k>(x) * (j + 1);
            }
        }; (cpp2_body_1.template operator()<j + cpp2_I_1>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(j), decltype(N)>, N - j>{});
    }; (cpp2_body.template operator()<cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(N)>, N>{});
    return s; 
}
#line 31 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto bounds() -> int{
    short constexpr lo{ -2 };
    short constexpr hi{ 2 };
    auto s {0}; 
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T v>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        static_assert(std::is_same_v<decltype(v),short>);
        s += v * v;
    }; (cpp2_body.template operator()<lo + cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(lo), decltype(hi)>, hi - lo + 1>{});
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        s += 1000;
    }; (cpp2_body.template operator()<cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(0)>, 0>{});
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<int u>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        static_assert(std::is_same_v<decltype(u),int>);
        s += u;
    }; (cpp2_body.template operator()<cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(3u)>, 3u>{});
    return s; 
}
#line 51 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto jumps() -> int{
    auto n {0}; 
    auto m {0}; 
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T i>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> bool {
        if constexpr (i % CPP2_ASSERT_NOT_ZERO_LITERAL(CPP2_TYPEOF(i),2) == 0) {
            return true;
        }
        for ( auto const& x : { 4, 5 } ) {
            if (x == i) {
                return false;
            }
        }
        m += i;
        return true;
#line 64 "pure2-for-constexpr.cpp2"
    }; static_cast<void>((... && (cpp2_body.template operator()<1 + cpp2_I>() && (static_cast<void>(++n), true)))); }(std::make_integer_sequence<std::common_type_t<decltype(1), decltype(5)>, 5 - 1 + 1>{});
    return cpp2::move(n) * 100 + cpp2::move(m); 
}
#line 69 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto sizes() -> std::size_t{
    std::size_t total {0}; 
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T i>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        std::array<int,i> arr {}; 
        total += CPP2_UFCS(size)(cpp2::move(arr));
    }; (cpp2_body.template operator()<1 + cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(1), decltype(N)>, N - 1>{});
    return total; 
}

class counter {
    private: int count {0}; 
    public: auto add() & -> void;

#line 83 "pure2-for-constexpr.cpp2"
    public: [[nodiscard]] auto get() const& -> int;
    public: counter() = default;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;

#line 84 "pure2-for-constexpr.cpp2"
};

//  Over a tuple-like value or a function parameter pack, the parameter
//  is each element in turn, of that element's own type
auto describe(cpp2::impl::in<std::tuple<int,double,std::string>> t) -> void;

#line 99 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto count_integers(auto const& ...args) -> int;

#line 109 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto first_negative(auto const& ...args) -> int;

#line 119 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto doubled(std::array<int,3> a) -> std::array<int,3>;

#line 124 "pure2-for-constexpr.cpp2"
auto main() -> int;
#line 99 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto count_integers(auto const& ...args) -> int{
    auto n {0}; 
    { [[maybe_unused]] auto const cpp2_body = [&](auto const& a) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        if constexpr (std::is_integral_v<std::remove_cvref_t<decltype(a)>>) {
            ++n;
        }
    }; (cpp2_body(args), ...); }
    return n; 
}
#line 109 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto first_negative(auto const& ...args) -> int{
    auto i {0}; 
    { [[maybe_unused]] auto const cpp2_body = [&](auto const& a) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> bool {
        if (cpp2::impl::cmp_less(a,0)) {
            return false;
        }
        return true;
#line 115 "pure2-for-constexpr.cpp2"
    }; static_cast<void>((... && (cpp2_body(args) && (static_cast<void>(++i), true)))); }
    return i; 
}
#line 119 "pure2-for-constexpr.cpp2"
[[nodiscard]] constexpr auto doubled(std::array<int,3> a) -> std::array<int,3>{
    [&]<std::size_t... cpp2_I>(std::index_sequence<cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto&& cpp2_range = a; [[maybe_unused]] auto const cpp2_body = [&](auto& e) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void { e *= 2;  }; using std::get; (cpp2_body(get<cpp2_I>(cpp2_range)), ...); }(std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<decltype(a)>>>{});
    return cpp2::move(a); 
}


//=== Cpp2 function definitions =================================================

#line 1 "pure2-for-constexpr.cpp2"

#line 80 "pure2-for-constexpr.cpp2"
    auto counter::add() & -> void{
        [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T i>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void { count += i;  }; (cpp2_body.template operator()<cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(3)>, 3>{});
    }
#line 83 "pure2-for-constexpr.cpp2"
    [[nodiscard]] auto counter::get() const& -> int { return count;  }

#line 88 "pure2-for-constexpr.cpp2"
auto describe(cpp2::impl::in<std::tuple<int,double,std::string>> t) -> void{
    [&]<std::size_t... cpp2_I>(std::index_sequence<cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto&& cpp2_range = t; [[maybe_unused]] auto const cpp2_body = [&](auto const& e) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(e)>,std::string>) {
            std::cout << " \"" << e << "\"";
        }
        else {
            std::cout << " " << e;
        }
    }; using std::get; (cpp2_body(get<cpp2_I>(cpp2_range)), ...); }(std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<decltype(t)>>>{});
}

#line 124 "pure2-for-constexpr.cpp2"
auto main() -> int{
    static_assert(dot({1.0, 2.0, 3.0, 4.0}, {1.0, 1.0, 1.0, 1.0}) == 10.0);
    static_assert(triangle({1.0, 2.0, 3.0, 4.0}) == 47.0);
    static_assert(bounds() == 13);
    static_assert(jumps() == 404);
    static_assert(sizes() == 6);
    static_assert(count_integers(1, 2.5, 'x', 4u) == 3);
    static_assert(first_negative(1, 2.0, -3, 4) == 2);
    static_assert(first_negative() == 0);
    static_assert(std::get<2>(doubled({1, 2, 3})) == 6);

    std::cout << "dot:      " + cpp2::to_string(dot({1.0, 2.0, 3.0, 4.0}, {1.0, 1.0, 1.0, 1.0})) + "\n";
    std::cout << "triangle: " + cpp2::to_string(triangle({1.0, 2.0, 3.0, 4.0})) + "\n";
    std::cout << "bounds:   " + cpp2::to_string(bounds()) + "\n";
    std::cout << "jumps:    " + cpp2::to_string(jumps()) + "\n";
    std::cout << "sizes:    " + cpp2::to_string(sizes()) + "\n";

    counter c {}; 
    CPP2_UFCS(add)(c);
    std::cout << "counter:  " + cpp2::to_string(CPP2_UFCS(get)(cpp2::move(c))) + "\n";

    std::cout << "values:  ";
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T i>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void { std::cout << " " << i;  }; (cpp2_body.template operator()<cpp2_I>(), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(5)>, 5>{});
    std::cout << "\n";

    std::cout << "tuple:   ";
    describe({1, 2.5, "three"});
    std::cout << "\n";

    std::cout << "pack:     " + cpp2::to_string(count_integers(1, 2.5, 'x', 4u)) + " " + cpp2::to_string(first_negative(1, 2.0, -3, 4)) + "\n";
    std::cout << "array:    " + cpp2::to_string(std::get<1>(doubled({1, 2, 3}))) + "\n";
}

