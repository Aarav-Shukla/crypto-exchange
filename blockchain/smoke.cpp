#include <iostream>
#include <span>

int main() {
    constexpr char label[] = "chain scaffold";
    std::cout << std::span{label}.data() << '\n';
}
