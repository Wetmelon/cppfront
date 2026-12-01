#include <iostream>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"

#line 5 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"
class scale;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"

#line 3 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"
[[nodiscard]] constexpr auto add(cpp2::impl::in<int> a, cpp2::impl::in<int> b) -> int;
#line 3 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"
[[nodiscard]] constexpr auto add(cpp2::impl::in<int> a, cpp2::impl::in<int> b) -> int{return a + b; }

class scale {
    public: int factor; 
    public: [[nodiscard]] constexpr auto apply(cpp2::impl::in<int> v) const& -> int;
    public: constexpr scale(auto&& factor_)
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(factor_), std::add_const_t<int>&>) ;

public: constexpr auto operator=(auto&& factor_) -> scale& 
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(factor_), std::add_const_t<int>&>) ;

#line 8 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"
};
#line 7 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"
    [[nodiscard]] constexpr auto scale::apply(cpp2::impl::in<int> v) const& -> int { return factor * v;  }


    constexpr scale::scale(auto&& factor_)
requires (std::is_convertible_v<CPP2_TYPEOF(factor_), std::add_const_t<int>&>) 
                                                                 : factor{ CPP2_FORWARD(factor_) }{}
constexpr auto scale::operator=(auto&& factor_) -> scale& 
requires (std::is_convertible_v<CPP2_TYPEOF(factor_), std::add_const_t<int>&>) {
                                                                 factor = CPP2_FORWARD(factor_);
                                                                 return *this;}
#line 9 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"

//  Cpp1 code after a Cpp2 section can call its '==' functions at compile time
static_assert(add(5, 6) == 11);
static_assert(scale(2).apply(add(1, 2)) == 6);

int main() {
    std::cout << add(5, 6) << " " << scale(2).apply(3) << "\n";
}


//=== Cpp2 function definitions =================================================

#line 1 "mixed-bugfix-for-constexpr-function-in-static-assert.cpp2"

