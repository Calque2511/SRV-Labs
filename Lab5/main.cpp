#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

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
    bool stopped = false;
    std::string ending;
    SpinMutex m;
    std::condition_variable_any changed;

    Dinner(int g, int e) : gluttony(g), efficiency_factor(e) {}

    void fat_guy(int id) {
        while (true) {
            std::unique_lock<SpinMutex> lock(m);
            changed.wait(lock, [&] { return stopped || !active[id] || (served && can_eat[id]); });
            if (stopped || !active[id]) return;
            if (dish[id] <= 0) {
                stopped = true;
                ending = "Кука уволили";
                changed.notify_all();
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
                ending = "Кука уволили";
                changed.notify_all();
                return;
            }
            if (active_count == 0) {
                stopped = true;
                ending = "Кук не получил зарплату.";
                changed.notify_all();
                return;
            }
            if (left_to_eat == 0) {
                served = false;
                changed.notify_all();
            }
        }
    }

    void cook() {
        while (true) {
            std::unique_lock<SpinMutex> lock(m);
            changed.wait(lock, [&] { return stopped || !served; });
            if (stopped) return;
            for (int i = 0; i < 3; ++i) {
                dish[i] += efficiency_factor;
                if (active[i]) can_eat[i] = true;
            }
            left_to_eat = active_count;
            served = true;
            lock.unlock();
            changed.notify_all();
            Sleep(10);
        }
    }

    std::string run() {
        std::thread guys[3];
        for (int i = 0; i < 3; ++i) guys[i] = std::thread(&Dinner::fat_guy, this, i);
        std::thread kitchen(&Dinner::cook, this);
        {
            std::unique_lock<SpinMutex> lock(m);
            changed.wait_for(lock, std::chrono::seconds(5), [&] { return stopped; });
            if (!stopped) {
                stopped = true;
                ending = "Кук уволился сам!";
            }
        }
        changed.notify_all();
        for (auto& guy : guys) guy.join();
        kitchen.join();
        std::cout << ending << "\nEaten: " << eaten[0] << " " << eaten[1] << " " << eaten[2]
                  << "\nDishes: " << dish[0] << " " << dish[1] << " " << dish[2] << '\n';
        return ending;
    }
};

int main() {
    const int g[3] = {3001, 10100, 3};
    const int e[3] = {1, 10100, 3};
    for (int i = 0; i < 3; ++i) {
        std::cout << "Scenario " << i + 1 << ": gluttony=" << g[i]
                  << ", efficiency=" << e[i] << '\n';
        Dinner test(g[i], e[i]);
        test.run();
        std::cout << '\n';
    }
}
