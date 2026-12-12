#include <ctime>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

std::mutex m;

void increment_loop(std::string name) {
    long double value = 0;
    const std::clock_t start = std::clock();
    do {
        value += 1e-9L;
    } while (std::clock() - start < CLOCKS_PER_SEC);

    m.lock();
    std::cout << name << ": " << value << std::endl;
    m.unlock();
}

int main() {
    std::thread thread1(increment_loop, "t1");
    std::thread thread2(increment_loop, "t2");
    std::thread thread3(increment_loop, "t3");
    thread1.join();
    thread2.join();
    thread3.join();
}
