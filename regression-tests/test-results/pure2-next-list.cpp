
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-next-list.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-next-list.cpp2"
//  A next-clause that is a list evaluates each element in order after every
//  iteration, as evaluating any list does, including after a continue

#line 4 "pure2-next-list.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-next-list.cpp2"

#line 4 "pure2-next-list.cpp2"
auto main() -> int{
    //  while: two steps, and a continue that still runs both
    auto i {0}; 
    auto j {10}; 
    for( ; cpp2::impl::cmp_less(i,4); 
    static_cast<void>(++i), static_cast<void>(--j) ) 
    {
        if (i == 1) {continue; }
        std::cout << i << ":" << j << " ";
    }
    std::cout << "| " << cpp2::move(i) << ":" << cpp2::move(j) << "\n";

    //  do-while and a range for
    auto k {0}; 
    auto n {0}; 
    do {
        n += k;
    } while ( [&]{ 
    static_cast<void>(++k), static_cast<void>(n *= 2) ; return true; }() && 
    cpp2::impl::cmp_less(k,3));
    auto count {0}; 
    for ( auto const& e : { 10, 20, 30 } )  { do {
        if (e == 20) {continue; }
        n += e;
    } while (false); static_cast<void>(++count), static_cast<void>(++n); }
    std::cout << cpp2::move(k) << " " << cpp2::move(n) << " " << cpp2::move(count) << "\n";

    //  for constexpr, and an empty list
    auto sum {0}; 
    auto steps {0}; 
    [&]<typename cpp2_T, cpp2_T... cpp2_I>(std::integer_sequence<cpp2_T, cpp2_I...>) CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA { [[maybe_unused]] auto const cpp2_body = [&]<cpp2_T v>() CPP2_FORCE_INLINE_LAMBDA_CLANG CPP2_FORCE_INLINE_LAMBDA -> void {
        sum += v;
    }; ((cpp2_body.template operator()<cpp2_I>(), static_cast<void>(++steps), static_cast<void>(sum += 100)), ...); }(std::make_integer_sequence<std::common_type_t<decltype(0), decltype(3)>, 3>{});
    for( ; cpp2::impl::cmp_less(steps,5);  ) {
        ++steps;
    }
    std::cout << cpp2::move(sum) << " " << cpp2::move(steps) << "\n";
}

