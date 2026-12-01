#include <ker/tokenizer/tokenizer.h>

#include <iostream>
#include <string>
#include <vector>
int main() {
    std::string str = ",test,";
    ker::tokenizer::tokenizer tokenizer(str, ',');
    std::vector<std::string> temp{tokenizer.begin(), tokenizer.end()};
    for (std::string& str : temp) {
        std::cout << str << std::endl;
    }
    return 0;
}