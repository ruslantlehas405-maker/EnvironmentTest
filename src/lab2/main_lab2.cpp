#include <iostream>
#include <string>

int RunTestsLab2();

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "test")
        return RunTestsLab2();

    std::cout << "Usage: lab2 test\n";
    return 0;
}
