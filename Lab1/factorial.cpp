#include "factorial_value.h"

#include <time.h>
#include <iostream>

using namespace std;

int main() {
    const unsigned int number = 10;
    const int repeats = 10000000;
    unsigned long long value = 0;

    clock_t start = clock();
    for (int i = 0; i < repeats; ++i) value = factorial(number);
    clock_t finish = clock();

    cout << number << "! = " << value << '\n';
    cout << "Repeats = " << repeats << '\n';
    cout << "Elapsed time = " << double(finish - start) / CLOCKS_PER_SEC << " s\n";
    return 0;
}
