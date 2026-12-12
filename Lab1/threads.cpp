#include "factorial_value.h"

#include <time.h>
#include <iostream>
#include <functional>
#include <thread>

using namespace std;

void Func(int count, unsigned int n, unsigned long long& answer) {
    for (int i = 0; i < count; ++i) answer = factorial(n);
}

int main() {
    int mode = 0;
    std::cout << "0 - both, 1 - sequential, 2 - parallel\n";
    std::cin >> std::ws;
    if (!std::cin.eof() && !(std::cin >> mode)) return 1;
    if (mode < 0 || mode > 2) return 1;

    const unsigned int number = 10;
    const int repeats = 10000000;
    unsigned long long a = 0, b = 0;

    if (mode != 2) {
        cout << "Two sequential calls:\n";
        clock_t seq_begin = clock();
        Func(repeats, number, a);
        Func(repeats, number, b);
        double seq_time = double(clock() - seq_begin) / CLOCKS_PER_SEC;
        cout << "Answers: " << a << ", " << b << "\n";
        cout << "Sequential total = " << seq_time << " s\n";
    }

    if (mode != 1) {
        cout << "Two threads:\n";
        clock_t par_begin = clock();
        thread t1(Func, repeats, number, ref(a));
        thread t2(Func, repeats, number, ref(b));
        t1.join();
        t2.join();
        double par_time = double(clock() - par_begin) / CLOCKS_PER_SEC;
        cout << "Answers: " << a << ", " << b << "\n";
        cout << "Parallel total = " << par_time << " s\n";
    }
    return 0;
}
