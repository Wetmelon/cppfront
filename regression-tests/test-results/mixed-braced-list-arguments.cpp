#include <cstddef>
#include <iostream>
#include <map>
#include <utility>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-braced-list-arguments.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-braced-list-arguments.cpp2"
#line 6 "mixed-braced-list-arguments.cpp2"

//  A matrix literal by rows, deduced through const T (&... rows)[Cs]
template<typename T, std::size_t R, std::size_t C>
struct mat {
    T e[R][C] = {};
    template<std::size_t... Cs>
        requires (sizeof...(Cs) == R && ((Cs == C) && ...))
    constexpr mat(const T (&... rows)[Cs]) {
        auto r = std::size_t{0};
        ([&] { for (auto c = std::size_t{0}; c < C; ++c) { e[r][c] = rows[c]; } ++r; }(), ...);
    }
};
template<typename T, std::size_t C, std::size_t... Cs>
mat(const T (&)[C], const T (&... rows)[Cs]) -> mat<T, 1 + sizeof...(Cs), C>;

//  Weights sized by the plant: the braces convert to weights<T, N> once a fixes T and N
template<typename T, std::size_t N>
struct weights {
    mat<T, N, N> q;
    T            r = 1;
};
template<typename T, std::size_t N>
constexpr auto design(mat<T, N, N> const& a, weights<T, N> const& w) -> T {
    return a.e[0][0] * w.q.e[N-1][N-1] + w.r;
}

#line 32 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto size_of(cpp2::impl::in<std::vector<int>> v = {1, 2, 3, 4}) -> std::size_t;

[[nodiscard]] auto twice(cpp2::impl::in<int> x) -> int;

[[nodiscard]] auto pairs() -> std::vector<std::pair<int,int>>;

[[nodiscard]] auto with_fold(auto const& ...xs) -> std::vector<int>
CPP2_REQUIRES ((std::is_convertible_v<CPP2_TYPEOF(xs), int> && ...)) ;

#line 40 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-braced-list-arguments.cpp2"

#line 32 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto size_of(cpp2::impl::in<std::vector<int>> v) -> std::size_t { return CPP2_UFCS(size)(v);  }

#line 34 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto twice(cpp2::impl::in<int> x) -> int { return 2 * x;  }

#line 36 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto pairs() -> std::vector<std::pair<int,int>> { return { {1, 2}, {3, 4} };  }

#line 38 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto with_fold(auto const& ...xs) -> std::vector<int>
requires ((std::is_convertible_v<CPP2_TYPEOF(xs), int> && ...))  { return { 0, (xs + ...) };  }

#line 40 "mixed-braced-list-arguments.cpp2"
[[nodiscard]] auto main() -> int{
    //  Initializer, unnamed object and assignment: rows nest as braces
    mat a {{1.0, 2.0}, {3.0, 4.0}}; 
    auto b {mat{{5.0, 6.0}, {7.0, 8.0}}}; 
    a = { {2.0, 0.0}, {0.0, 2.0} };
    std::cout << CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(a.e, 1), 1) << " " << CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(cpp2::move(b).e, 1), 0) << "\n";

    //  Call arguments, sized by another argument, nested
    mat q {{1.0, 0.0}, {0.0, 10.0}}; 
    std::cout << design(a, {cpp2::move(q), 2.0}) << " " << design(a, {{{1.0, 0.0}, {0.0, 3.0}}, 0.5}) << "\n";

    //  A single (x) is a grouping; grouping parens around a list are looked
    //  through; an empty () is a value-initialized argument; and a default
    //  argument is braced too
    std::cout << size_of({1, 2, 3}) << size_of({4, 5}) << size_of({}) << twice(((3))) << size_of() << "\n";

    //  Elements: an empty () is {}, and a list holding a fold is still a list
    std::vector<std::vector<int>> v {{}, {1, 2}}; 
    std::cout << CPP2_UFCS(size)(v) << CPP2_UFCS(size)(CPP2_ASSERT_IN_BOUNDS_LITERAL(v, 0)) << CPP2_UFCS(size)(CPP2_ASSERT_IN_BOUNDS_LITERAL(v, 1)) << CPP2_ASSERT_IN_BOUNDS_LITERAL(pairs(), 1).first << CPP2_ASSERT_IN_BOUNDS_LITERAL(with_fold(1, 2), 1) << "\n";

    //  A member call with '..' takes braces; UFCS can't forward them
    auto p {pairs()}; 
    p.push_back({5, 6});
    std::cout << CPP2_UFCS(back)(cpp2::move(p)).second << "\n";

    //  A list index is braced, not bounds checked, and kept whole inside the
    //  zero-division check's macro
    std::map<std::pair<int,int>,int> m {}; 
    (m[{1, 2}]) = 4;
    std::cout << 8 / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(8),(cpp2::move(m)[{1, 2}])) << "\n";
    return 0; 
}

