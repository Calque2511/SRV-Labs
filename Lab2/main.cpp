#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

std::mutex m;

void Func(std::string name) {
    long double i = 0;
    const std::clock_t start = std::clock();
    while (std::clock() - start < CLOCKS_PER_SEC) i += 0.000000001L;
    m.lock();
    std::cout << name << ": " << i << std::endl;
    m.unlock();
}

int main(int argc, char** argv) {
    bool without_mutex = argc > 1 && std::string(argv[1]) == "--no-mutex";
    std::cout << std::fixed << std::setprecision(12);
    if (without_mutex) {
        std::cout << "Run without mutex\n";
        auto unlocked = [](std::string name) {
            long double i = 0;
            const std::clock_t start = std::clock();
            while (std::clock() - start < CLOCKS_PER_SEC) i += 0.000000001L;
            std::cout << name << ": " << i << std::endl;
        };
        std::thread a(unlocked, "t1"), b(unlocked, "t2"), c(unlocked, "t3");
        a.join(); b.join(); c.join();
    } else {
        std::thread thread1(Func, "t1");
        std::thread thread2(Func, "t2");
        std::thread thread3(Func, "t3");
        thread1.join(); thread2.join(); thread3.join();
    }
    return 0;
}
