
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-damp-option.cpp2"

#line 3 "pure2-damp-option.cpp2"
namespace kind {
    class input_limits;
}
template<typename T> class input_limits;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-damp-option.cpp2"
// @option<kind>: an @aggregate whose option_kind names its kind, which is how a design call
// recognizes it in its trailing pack.
#line 3 "pure2-damp-option.cpp2"
namespace kind {
    class input_limits {};
}
template<typename T> class input_limits {
    public: T lower {-1}; 
    public: T upper {1}; 
    public: using option_kind = kind::input_limits;

#line 9 "pure2-damp-option.cpp2"
};
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-damp-option.cpp2"

#line 3 "pure2-damp-option.cpp2"
namespace kind {

}


#line 10 "pure2-damp-option.cpp2"
auto main() -> int{
    static_assert(std::is_same_v<input_limits<double>::option_kind,kind::input_limits>);
    input_limits<double> constexpr l{ -2.0, 2.0 };
    static_assert(l.upper == 2.0);
    std::cout << l.lower << " " << l.upper << "\n";
}

