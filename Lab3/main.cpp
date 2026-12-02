#include <iostream>
#include <mutex>
#include <string>
#include <thread>

int coins = 0;
int Bob_coins = 0;
int Tom_coins = 0;
int dead_coins = 0;
bool bob_turn = true;
int initial_coins = 0;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    while (true) {
        std::unique_lock<std::mutex> lock(m);
        if (coins == 0) break;
        bool my_turn = (name == "Bob") == bob_turn;
        if (!my_turn) {
            lock.unlock();
            std::this_thread::yield();
            continue;
        }
        --coins;
        ++thief_coins;
        bob_turn = !bob_turn;
        if (coins == 0 && initial_coins % 2 == 1) {
            --thief_coins;
            ++dead_coins;
        }
        std::cout << name << ": " << thief_coins << " " << companion_coins
                  << ", left = " << coins << ", dead = " << dead_coins << '\n';
    }
}

void run(int amount) {
    coins = initial_coins = amount;
    Bob_coins = Tom_coins = dead_coins = 0;
    bob_turn = true;
    std::thread bob(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread tom(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));
    bob.join(); tom.join();
    std::cout << "TOTAL: Bob=" << Bob_coins << " Tom=" << Tom_coins
              << " dead=" << dead_coins << " sum="
              << Bob_coins + Tom_coins + dead_coins << "\n\n";
}

int main(int argc, char** argv) {
    if (argc > 1) {
        run(std::stoi(argv[1]));
    } else {
        for (int n : {0, 1, 2, 5, 100, 101}) run(n);
    }
}
