#include <ctime>
#include <iostream>
#include <string>

using namespace std;

unsigned long long factorial(unsigned int n) {
    unsigned long long result = 1;
    for (unsigned int i = 2; i <= n; ++i) result *= i;
    return result;
}

int main(int argc, char** argv) {
    const unsigned int number = argc > 1 ? stoul(argv[1]) : 10;
    const int repeats = 10000000;
    volatile unsigned long long value = 0;

    clock_t start = clock();
    for (int i = 0; i < repeats; ++i) value = factorial(number);
    clock_t finish = clock();

    cout << number << "! = " << value << '\n';
    cout << "Repeats = " << repeats << '\n';
    cout << "Elapsed time = " << double(finish - start) / CLOCKS_PER_SEC << " s\n";
    return 0;
}
