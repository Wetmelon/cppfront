
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-damp-aggregate-result.cpp2"

#line 3 "pure2-damp-aggregate-result.cpp2"
template<typename T> class interval;
    

#line 8 "pure2-damp-aggregate-result.cpp2"
template<int N, typename T> class pair;
    

#line 14 "pure2-damp-aggregate-result.cpp2"
template<typename U, typename Store> class runtime;
template<typename T> class gains;
    

#line 21 "pure2-damp-aggregate-result.cpp2"
template<typename T> class plant;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-damp-aggregate-result.cpp2"
// @aggregate: a Cpp1 aggregate (literal, designated initializers, aggregate CTAD).
// @result: an @aggregate over T with a memberwise as<U>().
#line 3 "pure2-damp-aggregate-result.cpp2"
template<typename T> class interval {
    public: T lower {-1}; 
    public: T upper {1}; 
    public: template<typename U> [[nodiscard]] constexpr auto as() const& -> interval<U>;

#line 6 "pure2-damp-aggregate-result.cpp2"
};


template <typename T> template<typename U> [[nodiscard]] constexpr auto interval<T>::as() const& -> interval<U> { return { cpp2::unchecked_narrow<U>(lower), cpp2::unchecked_narrow<U>(upper) }; }
// A member whose type names T among other template arguments converts with as<U>() too
#line 8 "pure2-damp-aggregate-result.cpp2"
template<int N, typename T> class pair {
    public: T first {0}; 
    public: T second {0}; 
    public: template<typename U> [[nodiscard]] constexpr auto as() const& -> pair<N,U>;
};
#line 11 "pure2-damp-aggregate-result.cpp2"
    template <int N, typename T> template<typename U> [[nodiscard]] constexpr auto pair<N,T>::as() const& -> pair<N,U> { return { cpp2::unchecked_narrow<U>(first), cpp2::unchecked_narrow<U>(second) };  }

// @result<runtime>: the result names the runtime it deploys as, a template on the scalar and a store
template<typename U, typename Store> class runtime {
      public: runtime() = default;
      public: runtime(runtime const&) = delete; /* No 'that' constructor, suppress copy */
      public: auto operator=(runtime const&) -> void = delete;
};
#line 15 "pure2-damp-aggregate-result.cpp2"
template<typename T> class gains {
    public: T kp {0}; 
    public: interval<T> span {}; 
    public: pair<2,T> band {}; 
    public: bool ok {true}; 
    public: template<typename U> [[nodiscard]] constexpr auto as() const& -> gains<U>;
public: template<typename U, typename Store> using _law = runtime<U,Store>;

#line 20 "pure2-damp-aggregate-result.cpp2"
};


template <typename T> template<typename U> [[nodiscard]] constexpr auto gains<T>::as() const& -> gains<U> { return { cpp2::unchecked_narrow<U>(kp), CPP2_UFCS_TEMPLATE(as<U>)(span), CPP2_UFCS_TEMPLATE(as<U>)(band), ok }; }
template<typename T> class plant {
#line 22 "pure2-damp-aggregate-result.cpp2"
    public: T k {1}; 
    public: T tau {1}; 
};
[[nodiscard]] constexpr auto design(cpp2::impl::in<plant<double>> p) -> gains<double>;
#line 25 "pure2-damp-aggregate-result.cpp2"
[[nodiscard]] constexpr auto design(cpp2::impl::in<plant<double>> p) -> gains<double> { return { 1.0 / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(1.0),p.k), {-p.tau, p.tau}, {0.25, 0.5}, true };  }
gains<double> inline constexpr k{ design(plant<double>{2.0, 3.0}) };
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-damp-aggregate-result.cpp2"


#line 27 "pure2-damp-aggregate-result.cpp2"
auto main() -> int{
    static_assert(k.kp == 0.5 && k.span.upper == 3.0);
    gains<float> constexpr f{ CPP2_UFCS_TEMPLATE(as<float>)(k) };
    static_assert(f.kp == 0.5f && f.span.lower == -3.0f && f.band.second == 0.5f && f.ok);
    static_assert(std::is_same_v<gains<double>::_law<float,int>,runtime<float,int>>);
    std::cout << f.kp << " " << f.span.upper << "\n";
}

