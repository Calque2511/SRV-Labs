#include "factorial_value.h"

#include <time.h>
#include <chrono>
#include <iostream>
#include <functional>
#include <thread>

using namespace std;

void run_factorial(int count, unsigned int n, unsigned long long& answer) {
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
        auto seq_wall_begin = std::chrono::steady_clock::now();
        run_factorial(repeats, number, a);
        run_factorial(repeats, number, b);
        auto seq_wall_end = std::chrono::steady_clock::now();
        double seq_time = double(clock() - seq_begin) / CLOCKS_PER_SEC;
        double seq_wall = std::chrono::duration<double>(seq_wall_end - seq_wall_begin).count();
        cout << "Answers: " << a << ", " << b << "\n";
        cout << "Sequential total = " << seq_time << " s\n";
        cout << "Sequential steady_clock = " << seq_wall << " s\n";
    }

    if (mode != 1) {
        cout << "Two threads:\n";
        clock_t par_begin = clock();
        auto par_wall_begin = std::chrono::steady_clock::now();
        thread t1(run_factorial, repeats, number, ref(a));
        thread t2(run_factorial, repeats, number, ref(b));
        t1.join();
        t2.join();
        auto par_wall_end = std::chrono::steady_clock::now();
        double par_time = double(clock() - par_begin) / CLOCKS_PER_SEC;
        double par_wall = std::chrono::duration<double>(par_wall_end - par_wall_begin).count();
        cout << "Answers: " << a << ", " << b << "\n";
        cout << "Parallel total = " << par_time << " s\n";
        cout << "Parallel steady_clock = " << par_wall << " s\n";
    }
    return 0;
}
