
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-list-parameters-deduction-guides.cpp2"

#line 21 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t R, size_t C, typename T> class Matrix;
    

#line 35 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t NX, size_t NU, size_t NY, typename T> class StateSpace;
    

#line 43 "pure2-list-parameters-deduction-guides.cpp2"
template<typename T> class Box;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-list-parameters-deduction-guides.cpp2"

#line 5 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t N> [[nodiscard]] auto total(int const (&xs)[N]) -> int;

#line 11 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t N> [[nodiscard]] auto trace(double const (&m)[N][N]) -> double;

#line 17 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t ...Ns> [[nodiscard]] auto count_rows(double const (&... rows)[Ns]) -> size_t;

#line 21 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t R, size_t C, typename T> class Matrix {
    public: std::array<std::array<T,C>,R> e {}; 
    public: constexpr explicit Matrix();
    public: template<size_t ...Ns> constexpr Matrix(T const (&... rows)[Ns]);
#line 24 "pure2-list-parameters-deduction-guides.cpp2"
    public: template<size_t ...Ns> constexpr auto operator=(T const (&... rows)[Ns]) -> Matrix& ;
    public: Matrix(Matrix const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(Matrix const&) -> void = delete;


#line 32 "pure2-list-parameters-deduction-guides.cpp2"
};
template<typename T, size_t N, size_t... Ns> Matrix(T const (&first)[N], T const (&... rest)[Ns]) -> Matrix<1 + sizeof...(Ns),N,T>;
#line 23 "pure2-list-parameters-deduction-guides.cpp2"
    template <size_t R, size_t C, typename T> constexpr Matrix<R,C,T>::Matrix(){}
#line 24 "pure2-list-parameters-deduction-guides.cpp2"
    template <size_t R, size_t C, typename T> template<size_t ...Ns> constexpr Matrix<R,C,T>::Matrix(T const (&... rows)[Ns]){
        size_t r {0}; 
        { [[maybe_unused]] auto const cpp2_body = [&](auto const& row) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
{
size_t j{0};
#line 27 "pure2-list-parameters-deduction-guides.cpp2"
            for( ; cpp2::impl::cmp_less(j,C); ++j ) {CPP2_ASSERT_IN_BOUNDS(CPP2_ASSERT_IN_BOUNDS(e, r), j) = CPP2_ASSERT_IN_BOUNDS(row, j); }
}
#line 28 "pure2-list-parameters-deduction-guides.cpp2"
            ++r;
        }; (cpp2_body(rows), ...); }
    }
#line 24 "pure2-list-parameters-deduction-guides.cpp2"
    template <size_t R, size_t C, typename T> template<size_t ...Ns> constexpr auto Matrix<R,C,T>::operator=(T const (&... rows)[Ns]) -> Matrix& {
        e = {};
#line 25 "pure2-list-parameters-deduction-guides.cpp2"
        size_t r {0}; 
        { [[maybe_unused]] auto const cpp2_body = [&](auto const& row) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
{
size_t j{0};
#line 27 "pure2-list-parameters-deduction-guides.cpp2"
            for( ; cpp2::impl::cmp_less(j,C); ++j ) {CPP2_ASSERT_IN_BOUNDS(CPP2_ASSERT_IN_BOUNDS(e, r), j) = CPP2_ASSERT_IN_BOUNDS(row, j); }
}
#line 28 "pure2-list-parameters-deduction-guides.cpp2"
            ++r;
        }; (cpp2_body(rows), ...); }
        return *this;
#line 30 "pure2-list-parameters-deduction-guides.cpp2"
    }

#line 35 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t NX, size_t NU, size_t NY, typename T> class StateSpace {
    public: Matrix<NX,NX,T> A {}; 
    public: Matrix<NX,NU,T> B {}; 
    public: Matrix<NY,NX,T> C {}; 

};
template<size_t NX, size_t NU, size_t NY, typename T> StateSpace(T const (&A)[NX][NX], T const (&B)[NX][NU], T const (&C)[NY][NX]) -> StateSpace<NX, NU, NY, T>;

template<typename T> class Box {
    public: T v {}; 
    public: constexpr Box(T const& x);
#line 45 "pure2-list-parameters-deduction-guides.cpp2"
    public: constexpr auto operator=(T const& x) -> Box& ;
    public: Box(Box const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(Box const&) -> void = delete;


#line 47 "pure2-list-parameters-deduction-guides.cpp2"
};
template<typename T> Box(T x) -> Box<T>;
#line 45 "pure2-list-parameters-deduction-guides.cpp2"
    template <typename T> constexpr Box<T>::Box(T const& x)
                                     : v{ x }{}
#line 45 "pure2-list-parameters-deduction-guides.cpp2"
    template <typename T> constexpr auto Box<T>::operator=(T const& x) -> Box& {
                                     v = x;
                                     return *this; }

#line 49 "pure2-list-parameters-deduction-guides.cpp2"
StateSpace inline constexpr plant{ {{0.0, 1.0}, {0.0, -20.0}}, {{0.0}, {200.0}}, {{1.0, 0.0}} };

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-list-parameters-deduction-guides.cpp2"
//  List parameters, [N] T: a reference to a Cpp1 array, whose bounds a list
//  argument deduces. A constructor without a body is a deduction guide. With
//  both, a type's literal deduces its sizes from the lists' shapes.

#line 5 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t N> [[nodiscard]] auto total(int const (&xs)[N]) -> int{
    auto s {0}; 
    for ( auto const& x : xs ) {s += x; }
    return s; 
}

#line 11 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t N> [[nodiscard]] auto trace(double const (&m)[N][N]) -> double{
    auto t {0.0}; 
{
size_t i{0};
#line 13 "pure2-list-parameters-deduction-guides.cpp2"
    for( ; cpp2::impl::cmp_less(i,N); ++i ) {t += CPP2_ASSERT_IN_BOUNDS(CPP2_ASSERT_IN_BOUNDS(m, i), i); }
}
#line 14 "pure2-list-parameters-deduction-guides.cpp2"
    return t; 
}

#line 17 "pure2-list-parameters-deduction-guides.cpp2"
template<size_t ...Ns> [[nodiscard]] auto count_rows(double const (&... rows)[Ns]) -> size_t { return sizeof...(rows);  }

//  A matrix written by rows: a constructor from the rows, and a guide that
//  deduces its rows, columns and scalar from them

#line 34 "pure2-list-parameters-deduction-guides.cpp2"
//  An aggregate whose guide deduces every size from [A, B, C]

#line 42 "pure2-list-parameters-deduction-guides.cpp2"
//  A guide on the type's own parameters, from a constructor's argument

#line 51 "pure2-list-parameters-deduction-guides.cpp2"
auto main() -> int{
    static_assert(CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(plant.A.e, 1), 1) == -20.0 && CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(plant.B.e, 1), 0) == 200.0 && CPP2_UFCS(size)(plant.C.e) == 1);

    Matrix m {{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}}; 
    Box b {7}; 
    std::cout << total({1, 2, 3}) << " " << trace({{1.0, 2.0}, {3.0, 4.0}}) << " " << count_rows({1.0}, {2.0, 3.0}) << "\n";
    std::cout << CPP2_UFCS(size)(m.e) << "x" << CPP2_UFCS(size)(CPP2_ASSERT_IN_BOUNDS_LITERAL(m.e, 0)) << " " << CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(m.e, 1), 2) << " " << cpp2::move(b).v << "\n";
    std::cout << CPP2_UFCS(size)(plant.A.e) << CPP2_UFCS(size)(CPP2_ASSERT_IN_BOUNDS_LITERAL(plant.B.e, 0)) << CPP2_UFCS(size)(plant.C.e) << " " << CPP2_ASSERT_IN_BOUNDS_LITERAL(CPP2_ASSERT_IN_BOUNDS_LITERAL(plant.B.e, 1), 0) << "\n";
}

