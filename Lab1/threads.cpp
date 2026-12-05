#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

unsigned long long factorial(unsigned int n) {
    unsigned long long result = 1;
    for (unsigned int i = 2; i <= n; ++i) result *= i;
    return result;
}

unsigned long long many_factorials(int count, unsigned int n) {
    volatile unsigned long long check = 0;
    for (int i = 0; i < count; ++i) check = factorial(n);
    return check;
}

void Func(string name, int count, unsigned int n, unsigned long long& answer) {
    auto begin = chrono::steady_clock::now();
    answer = many_factorials(count, n);
    chrono::duration<double> time = chrono::steady_clock::now() - begin;
    cout << name << ": " << answer << ", time = " << time.count() << " s\n";
}

int main(int argc, char** argv) {
    const unsigned int number = argc > 1 ? stoul(argv[1]) : 10;
    const int repeats = 10000000;
    unsigned long long a = 0, b = 0;

    cout << "Two sequential calls:\n";
    auto seq_begin = chrono::steady_clock::now();
    Func("first", repeats, number, a);
    Func("second", repeats, number, b);
    chrono::duration<double> seq_time = chrono::steady_clock::now() - seq_begin;
    cout << "Sequential total = " << seq_time.count() << " s\n";

    cout << "Two threads:\n";
    auto par_begin = chrono::steady_clock::now();
    thread t1(Func, "t1", repeats, number, ref(a));
    thread t2(Func, "t2", repeats, number, ref(b));
    t1.join();
    t2.join();
    chrono::duration<double> par_time = chrono::steady_clock::now() - par_begin;
    cout << "Parallel total = " << par_time.count() << " s\n";
    return 0;
}
