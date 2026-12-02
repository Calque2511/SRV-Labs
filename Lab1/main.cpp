#include <chrono>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

unsigned long long factorial(unsigned int n) {
    unsigned long long result = 1;
    for (unsigned int i = 2; i <= n; ++i) result *= i;
    return result;
}

unsigned long long many_factorials(int count) {
    volatile unsigned long long check = 0;
    for (int i = 0; i < count; ++i) check = factorial(10);
    return check;
}

void Func(string name, int count, unsigned long long& answer) {
    auto begin = chrono::steady_clock::now();
    answer = many_factorials(count);
    chrono::duration<double> time = chrono::steady_clock::now() - begin;
    cout << name << ": " << answer << ", time = " << time.count() << " s\n";
}

int main() {
    cout << "1.1 Correct reverse output:\n";
    string s = "01234";
    for (size_t i = s.size(); i-- > 0;) cout << s[i] << '\n';

    const int repeats = 10000000;
    clock_t start = clock();
    volatile unsigned long long value = 0;
    for (int i = 0; i < repeats; ++i) value = factorial(10);
    clock_t finish = clock();
    cout << "\n1.2 10! = " << value << ", repeats = " << repeats << '\n';
    cout << "clock time = " << double(finish - start) / CLOCKS_PER_SEC << " s\n";

    cout << "\n1.3 Two sequential calls:\n";
    unsigned long long a = 0, b = 0;
    auto seq_begin = chrono::steady_clock::now();
    Func("first", repeats, a);
    Func("second", repeats, b);
    chrono::duration<double> seq_time = chrono::steady_clock::now() - seq_begin;
    cout << "Sequential total = " << seq_time.count() << " s\n";

    cout << "Two threads:\n";
    auto par_begin = chrono::steady_clock::now();
    thread t1(Func, "t1", repeats, ref(a));
    thread t2(Func, "t2", repeats, ref(b));
    t1.join();
    t2.join();
    chrono::duration<double> par_time = chrono::steady_clock::now() - par_begin;
    cout << "Parallel total = " << par_time.count() << " s\n";
    return 0;
}
