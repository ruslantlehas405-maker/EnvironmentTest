#include <iostream>

static const char* compilerName() {
#if defined(_MSC_VER)
    return "MSVC";
#elif defined(__clang__)
    return "Clang";
#elif defined(__GNUC__)
    return "GCC";
#else
    return "Unknown";
#endif
}

static long compilerVersion() {
#if defined(_MSC_VER)
    return _MSC_VER;
#elif defined(__clang__)
    return __clang_major__ * 100 + __clang_minor__;
#elif defined(__GNUC__)
    return __GNUC__ * 100 + __GNUC_MINOR__;
#else
    return 0;
#endif
}

static const char* cppStandard() {
    switch (__cplusplus) {
        case 199711L: return "C++98";
        case 201103L: return "C++11";
        case 201402L: return "C++14";
        case 201703L: return "C++17";
        case 202002L: return "C++20";
        default: return "Unknown";
    }
}

int main() {
    std::cout << "Compiler: " << compilerName() << " "
              << compilerVersion() << "\n";
    std::cout << "__cplusplus: " << __cplusplus
              << " (" << cppStandard() << ")\n";
#ifdef NDEBUG
    std::cout << "Build type: Release (NDEBUG is defined)\n";
#else
    std::cout << "Build type: Debug (NDEBUG is not defined)\n";
#endif
    if (sizeof(void*) == 8)
        std::cout << "Pointer size: 8 bytes (64-bit platform)\n";
    else
        std::cout << "Pointer size: 4 bytes (32-bit platform)\n";
    return 0;
}
