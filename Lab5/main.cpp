#include <algorithm>
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

class SpinMutex {
    std::atomic<bool> busy{false};
public:
    void lock() {
        bool expected = false;
        while (!busy.compare_exchange_weak(expected, true)) {
            expected = false;
            std::this_thread::yield();
        }
    }
    void unlock() { busy.store(false); }
};

class Dinner {
public:
    int gluttony;
    int efficiency_factor;
    int dish[3] = {3000, 3000, 3000};
    int eaten[3] = {0, 0, 0};
    bool active[3] = {true, true, true};
    int active_count = 3;
    int left_to_eat = 0;
    bool served = false;
    bool can_eat[3] = {false, false, false};
    std::atomic<bool> stopped{false};
    std::string ending;
    SpinMutex m;

    Dinner(int g, int e) : gluttony(g), efficiency_factor(e) {}

    void fat_guy(int id) {
        while (true) {
            std::unique_lock<SpinMutex> lock(m);
            if (stopped || !active[id]) return;
            if (!served || !can_eat[id]) {
                lock.unlock();
                std::this_thread::yield();
                continue;
            }
            if (dish[id] <= 0) {
                stopped = true;
                ending = "Kuka uvolili";
                return;
            }
            int portion = std::min(gluttony, dish[id]);
            dish[id] -= portion;
            eaten[id] += portion;
            can_eat[id] = false;
            --left_to_eat;
            if (eaten[id] > 10000) {
                active[id] = false;
                --active_count;
            }
            if (dish[id] == 0) {
                stopped = true;
                ending = "Kuka uvolili";
                return;
            }
            if (active_count == 0) {
                stopped = true;
                ending = "Kuk ne poluchil zarplatu";
                return;
            }
            if (left_to_eat == 0) served = false;
        }
    }

    void cook() {
        while (!stopped) {
            {
                std::lock_guard<SpinMutex> lock(m);
                if (!served && active_count > 0) {
                    for (int i = 0; i < 3; ++i) {
                        dish[i] += efficiency_factor;
                        if (active[i]) can_eat[i] = true;
                    }
                    left_to_eat = active_count;
                    served = true;
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }

    std::string run() {
        std::thread guys[3];
        for (int i = 0; i < 3; ++i) guys[i] = std::thread(&Dinner::fat_guy, this, i);
        std::thread kitchen(&Dinner::cook, this);
        std::this_thread::sleep_for(std::chrono::seconds(5));
        {
            std::lock_guard<SpinMutex> lock(m);
            if (!stopped) {
                stopped = true;
                ending = "Kuk uvilnelsya sam";
            }
        }
        for (auto& guy : guys) guy.join();
        kitchen.join();
        std::cout << ending << "\nEaten: " << eaten[0] << " " << eaten[1] << " " << eaten[2]
                  << "\nDishes: " << dish[0] << " " << dish[1] << " " << dish[2] << '\n';
        return ending;
    }
};

int main() {
    const int g[3] = {100, 100, 3};
    const int e[3] = {1, 1000, 3};
    for (int i = 0; i < 3; ++i) {
        std::cout << "Scenario " << i + 1 << ": gluttony=" << g[i]
                  << ", efficiency=" << e[i] << '\n';
        Dinner test(g[i], e[i]);
        test.run();
        std::cout << '\n';
    }
}
