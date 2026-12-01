
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-bugfix-for-non-local-function-expression-body.cpp2"

#line 5 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
namespace n {

#line 20 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
}

class t;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
//  The declarations in the body of a function expression that is not in a
//  function body, such as one in the initializer of a namespace-scope '=='
//  object or of a data member, are emitted with the rest of its body

#line 5 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
namespace n {
    double inline constexpr gain{ 9.81 };

    //  The local 'gain' hides n::gain
    auto inline constexpr x{ []() -> auto{
        auto gain {1.0}; 
        return gain; 
    }() };

    auto inline constexpr y{ []() -> auto{int constexpr c{ 2 };
return c; }() };
    auto inline constexpr z{ []() -> auto{
        auto v {4}; 
        return [_0 = cpp2::move(v)]() mutable -> int{auto w {_0}; return w; }(); 
    }() };
}

class t {
    public: int m {[]() -> int{auto v {5}; return v; }()}; 
    public: static const int k;

    public: t() = default;
    public: t(t const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(t const&) -> void = delete;
};
#line 26 "pure2-bugfix-for-non-local-function-expression-body.cpp2"

auto main() -> int;
#line 24 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
    inline CPP2_CONSTEXPR int t::k{ []() -> int{auto v {6}; return v; }() };


//=== Cpp2 function definitions =================================================

#line 1 "pure2-bugfix-for-non-local-function-expression-body.cpp2"

#line 5 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
namespace n {

#line 20 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
}

#line 27 "pure2-bugfix-for-non-local-function-expression-body.cpp2"
auto main() -> int{
    static_assert(n::x == 1.0 && n::y == 2 && n::z == 4 && t::k == 6);
    t a {}; 
    std::cout << n::x << " " << cpp2::move(a).m << "\n";
}

