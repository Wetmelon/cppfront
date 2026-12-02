
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-for-constexpr-closures.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-for-constexpr-closures.cpp2"
//  Lists of closures: a tuple or a pack of them, each of its own type, called in order by
//  for constexpr (unrolled, no heap); std::function for one element type in a run-time loop; and
//  a next-clause list of calls. A capturing closure is mutable, so it is called through inout or
//  forward, not the default in (a const&).

#line 6 "pure2-for-constexpr-closures.cpp2"
auto call_all(auto&& ...fs) -> void;

#line 10 "pure2-for-constexpr-closures.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-for-constexpr-closures.cpp2"

#line 6 "pure2-for-constexpr-closures.cpp2"
auto call_all(auto&& ...fs) -> void{
    { [[maybe_unused]] auto const cpp2_body = [&](auto&& f) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {CPP2_FORWARD(f)(); }; (cpp2_body(CPP2_FORWARD(fs)), ...); }
}

#line 10 "pure2-for-constexpr-closures.cpp2"
auto main() -> int{
    auto i {0}; 
    auto j {10}; 

    //  A tuple of closures, each of its own type, called in order (unrolled at compile time)
    std::tuple steps {[_0 = (&i)]() mutable -> decltype(auto) { return ++*cpp2::impl::assert_not_null(_0);  }, [_0 = (&j)]() mutable -> decltype(auto) { return --*cpp2::impl::assert_not_null(_0);  }}; 
    [&]<std::size_t... cpp2_I>(std::index_sequence<cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto&& cpp2_range = cpp2::move(steps); [[maybe_unused]] auto const cpp2_body = [&](auto& s) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {s(); }; using std::get; (cpp2_body(get<cpp2_I>(cpp2_range)), ...); }(std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<decltype(cpp2::move(steps))>>>{});
    std::cout << i << ":" << j << "\n";

    //  The same through a pack
    call_all([_0 = (&i)]() mutable -> decltype(auto) { return ++*cpp2::impl::assert_not_null(_0);  }, [_0 = (&j)]() mutable -> decltype(auto) { return --*cpp2::impl::assert_not_null(_0);  });
    std::cout << cpp2::move(i) << ":" << cpp2::move(j) << "\n";

    //  Type-erased: one element type, a run-time loop
    std::array<std::function<int(int)>,2> table {[](cpp2::impl::in<int> x) -> int { return x + 1;  }, [](cpp2::impl::in<int> x) -> int { return x * 2;  }}; 
    for ( auto const& f : cpp2::move(table) ) {std::cout << f(10) << " "; }
    std::cout << "\n";

    //  A while loop's next as a list of calls
    auto k {0}; 
    auto bump {[_0 = (&k)]() mutable -> decltype(auto) { return ++*cpp2::impl::assert_not_null(_0);  }}; 
    for( ; cpp2::impl::cmp_less(k,3); static_cast<void>(bump()), static_cast<void>(bump()) ) {}
    std::cout << cpp2::move(k) << "\n";
}

