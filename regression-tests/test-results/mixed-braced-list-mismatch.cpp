#include <cstddef>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-braced-list-mismatch.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-braced-list-mismatch.cpp2"
#line 2 "mixed-braced-list-mismatch.cpp2"

//  A column vector literal, flat or from an array, deduced through const T (&)[N]
template<typename T, std::size_t N>
struct col {
    T e[N] = {};
    constexpr col(const T (&a)[N]) { for (auto i = std::size_t{0}; i < N; ++i) { e[i] = a[i]; } }
    template<typename... Ts>
        requires (sizeof...(Ts) == N)
    constexpr col(Ts... ts) : e{T(ts)...} { }
};
template<typename T, std::size_t N>
col(const T (&)[N]) -> col<T, N>;
template<typename T, typename... Ts>
col(T, Ts...) -> col<T, 1 + sizeof...(Ts)>;

#line 17 "mixed-braced-list-mismatch.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-braced-list-mismatch.cpp2"

#line 17 "mixed-braced-list-mismatch.cpp2"
auto main() -> int{
    //  Rows don't fit a column vector: this is a Cpp1 error, not col{2.0, 4.0}
    //  picked by the comma operator
    col constexpr x{ {1.0, 2.0}, {3.0, 4.0} };
    static_cast<void>(x);
}

