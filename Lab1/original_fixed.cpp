#include <iostream>
#include <string>

int main() {
    const std::string s = "01234";
    // Начинаем с длины: s[i - 1] остаётся в границах строки даже на последнем шаге.
    for (auto i = s.size(); i > 0; --i) {
        std::cout << s[i - 1] << '\n';
    }
}
