
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"

#line 5 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
namespace n {

#line 21 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
}

#line 24 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
class point;
    

#line 42 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
class pair;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
//  A '==' function, and a type's '==' members and object aliases, are defined
//  after the run of function declarations they belong to (before the next type,
//  object, alias or namespace), so that the constants after it can use them

#line 5 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
namespace n {

//  'twice' calls 'one', declared after it in the same run of functions
[[nodiscard]] constexpr auto twice() -> double;

#line 12 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
[[nodiscard]] constexpr auto one() -> double;
#line 8 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
[[nodiscard]] constexpr auto twice() -> double{
    auto a {one()}; // a comment in an early definition
    return cpp2::move(a) + one(); 
}
#line 12 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
[[nodiscard]] constexpr auto one() -> double { return 1.0;  }

double inline constexpr x{ twice() };

//  A deduced return type, and a function template
[[nodiscard]] constexpr auto answer() -> auto;
template<typename T> [[nodiscard]] constexpr auto id(T const& v) -> T;
#line 17 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
[[nodiscard]] constexpr auto answer() -> auto { return 42;  }
#line 18 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
template<typename T> [[nodiscard]] constexpr auto id(T const& v) -> T { return v;  }
auto inline constexpr y{ id(answer()) };

}

//  A type's '==' constructors, members and object alias, and a nested type's member
class point {
    public: int x {0}; 
    public: int y {0}; 
    public: constexpr explicit point();
    public: constexpr point(cpp2::impl::in<int> v);
#line 28 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    public: constexpr auto operator=(cpp2::impl::in<int> v) -> point& ;
    public: [[nodiscard]] constexpr auto sum() const& -> int;
    public: static const point origin;

    public: class inner {
        public: [[nodiscard]] constexpr static auto twice(cpp2::impl::in<int> v) -> int;
        public: inner() = default;
        public: inner(inner const&) = delete; /* No 'that' constructor, suppress copy */
        public: auto operator=(inner const&) -> void = delete;

#line 34 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    };

    public: point(point const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(point const&) -> void = delete;
};
#line 36 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
#line 27 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    constexpr point::point(){}
#line 28 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    constexpr point::point(cpp2::impl::in<int> v)
                                                : x{ v }
                                                , y{ v + 1 }{}
#line 28 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    constexpr auto point::operator=(cpp2::impl::in<int> v) -> point& {
                                                x = v;
                                                y = v + 1;
                                                return *this; }
#line 29 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    [[nodiscard]] constexpr auto point::sum() const& -> int { return x + y;  }
#line 30 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
    inline CPP2_CONSTEXPR point point::origin{  };
#line 33 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
        [[nodiscard]] constexpr auto point::inner::twice(cpp2::impl::in<int> v) -> int { return 2 * v;  }

#line 37 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
point inline constexpr p{ 3 };
int inline constexpr s{ CPP2_UFCS_NONLOCAL(sum)(p) + point::inner::twice(p.x) };
int inline constexpr o{ CPP2_UFCS_NONLOCAL(sum)(point::origin) };

//  An @struct, whose generated constructors are '=='
class pair {
    public: int a; 
    public: int b; 
    public: constexpr pair(auto&& a_, auto&& b_)
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(a_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(b_), std::add_const_t<int>&>) ;

#line 45 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
};


constexpr pair::pair(auto&& a_, auto&& b_)
requires (std::is_convertible_v<CPP2_TYPEOF(a_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(b_), std::add_const_t<int>&>) 
                                                                              : a{ CPP2_FORWARD(a_) }
                                                                              , b{ CPP2_FORWARD(b_) }{}
pair inline constexpr q{ 1, 2 };
#line 47 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"

#line 5 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
namespace n {

#line 21 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
}

#line 48 "pure2-bugfix-for-constexpr-function-in-constant.cpp2"
auto main() -> int{
    static_assert(n::x == 2.0 && n::y == 42);
    static_assert(s == 13 && o == 0 && q.b == 2);
    std::cout << n::x << " " << n::y << " " << s << " " << q.a << "\n";
}

