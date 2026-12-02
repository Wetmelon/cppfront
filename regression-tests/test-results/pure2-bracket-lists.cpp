
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-bracket-lists.cpp2"

#line 6 "pure2-bracket-lists.cpp2"
class point;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-bracket-lists.cpp2"
//  A list is written in brackets and lowers to a braced-init-list;
//  parentheses only group (see pure2-bracket-lists-paren-error.cpp2)

#line 4 "pure2-bracket-lists.cpp2"
[[nodiscard]] auto count(cpp2::impl::in<std::vector<int>> v) -> int;

class point {public: int x {0}; public: int y {0}; 
public: constexpr point(auto&& x_, auto&& y_)
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(x_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(y_), std::add_const_t<int>&>) ;
public: constexpr point();
};
#line 7 "pure2-bracket-lists.cpp2"

//  A return and a default argument
[[nodiscard]] auto origin_plus(cpp2::impl::in<int> dx) -> point;
[[nodiscard]] auto sum(cpp2::impl::in<std::vector<int>> v = {1, 2, 3}) -> int;

#line 16 "pure2-bracket-lists.cpp2"
auto main() -> int;

constexpr point::point(auto&& x_, auto&& y_)
requires (std::is_convertible_v<CPP2_TYPEOF(x_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(y_), std::add_const_t<int>&>) 
                                                                              : x{ CPP2_FORWARD(x_) }
                                                                              , y{ CPP2_FORWARD(y_) }{}
constexpr point::point(){}


//=== Cpp2 function definitions =================================================

#line 1 "pure2-bracket-lists.cpp2"

#line 4 "pure2-bracket-lists.cpp2"
[[nodiscard]] auto count(cpp2::impl::in<std::vector<int>> v) -> int { return cpp2::unchecked_narrow<int>(CPP2_UFCS(ssize)(v));  }

#line 9 "pure2-bracket-lists.cpp2"
[[nodiscard]] auto origin_plus(cpp2::impl::in<int> dx) -> point { return { dx, 1 };  }
#line 10 "pure2-bracket-lists.cpp2"
[[nodiscard]] auto sum(cpp2::impl::in<std::vector<int>> v) -> int{
    auto s {0}; 
    for ( auto const& e : v ) {s += e; }
    return s; 
}

#line 16 "pure2-bracket-lists.cpp2"
auto main() -> int{
    //  One element and none: [x] is a list of one, [] an empty list,
    //  (x) only a grouping
    std::vector<int> one {7}; 
    std::vector<int> none {}; 
    std::cout << count(cpp2::move(one)) << count(cpp2::move(none)) << count({4}) << count({}) << (2 + 3) << "\n";

    //  Constructor arguments and a list are different things in Cpp1, and
    //  each has one spelling: a call T(a, b), or a list [a, b]
    auto args {std::vector<int>(3, 1)}; 
    std::vector<int> list {3, 1}; 
    std::cout << count(cpp2::move(args)) << count(cpp2::move(list)) << "\n";

    //  Nested lists, with one-element rows and columns
    std::vector<std::vector<int>> column {{0}, {200}}; 
    std::vector<std::vector<int>> row {{1, 0}}; 
    std::cout << CPP2_UFCS(size)(column) << CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(column, 1), 0) << CPP2_UFCS(size)(row) << CPP2_UFCS(size)(CPP2_ASSERT_IN_BOUNDS_LITERAL(row, 0)) << "\n";

    //  An unnamed object, a range, a return and a default argument
    auto p {point{3, 4}}; 
    std::cout << p.x + p.y << origin_plus(5).x << sum() << sum({10}) << "\n";
    for ( auto const& e : { 1, 2, 3 } ) {std::cout << e; }
    std::cout << "\n";
}

