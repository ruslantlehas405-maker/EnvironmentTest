#include <iostream>
#include <string>

int RunTestsLab3();

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "test") {
        return RunTestsLab3();
    }
    std::cout << "Usage: lab3 test\n";
    return 0;
}