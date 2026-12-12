#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <random>
#include <thread>
#include <vector>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#endif

struct Position { double x; double y; };
struct Node {
    Position data;
    Node* next;
};
struct Snapshot {
    Node* head;
    std::uint64_t version;
};

class LockFreeVersionedStack {
    Snapshot empty_{nullptr, 0};
    std::atomic<Snapshot*> current_{&empty_};
    std::vector<Node*> trash_;
    std::vector<Snapshot*> snapshots_;
public:
    void publish(const std::vector<Position>& values, int remove_count) {
        Snapshot* previous = current_.load(std::memory_order_relaxed);
        Node* current = previous->head;
        for (int i = 0; i < remove_count && current; ++i) {
            trash_.push_back(current);
            current = current->next;
        }
        std::uint64_t next_version = previous->version + 1;
        for (const Position& p : values) current = new Node{p, current};
        Snapshot* next = new Snapshot{current, next_version};
        snapshots_.push_back(next);
        current_.store(next, std::memory_order_release);
    }
    const Snapshot* snapshot() const { return current_.load(std::memory_order_acquire); }
    std::uint64_t last_version() const { return current_.load(std::memory_order_acquire)->version; }
    void clear() {
        Node* p = current_.load()->head;
        while (p) { Node* next = p->next; delete p; p = next; }
        for (Node* old : trash_) delete old;
        for (Snapshot* state : snapshots_) delete state;
        trash_.clear();
        snapshots_.clear();
        current_ = &empty_;
    }
};

bool check_stack(const Node* node, double step) {
    constexpr double eps = 1e-9;
    const Node* previous = nullptr;
    for (const Node* p = node; p; p = p->next) {
        if (!std::isfinite(p->data.x) || !std::isfinite(p->data.y)) return false;
        if (p->data.x < -eps || p->data.x > 4.0 + eps) return false;
        if (std::abs(p->data.y - (-p->data.x * p->data.x + 4.0 * p->data.x)) > eps) return false;
        if (previous && std::abs(previous->data.x - p->data.x - step) > eps) return false;
        previous = p;
    }
    return true;
}

bool memory_kb(size_t& result) {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS info{};
    if (GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info))) {
        result = info.WorkingSetSize / 1024;
        return true;
    }
#endif
    return false;
}

int main() {
    constexpr int N = 80;
    constexpr double step = 4.0 / N;
    constexpr int readers_num = 4;
    constexpr int seed = 2411;
    constexpr int duration_sec = 5;
    LockFreeVersionedStack stack;
    std::atomic<bool> running{true};
    std::atomic<int> errors{0};
    std::vector<std::uint64_t> checks(readers_num, 0);
    std::vector<std::uint64_t> versions_read(readers_num, 0);
    std::vector<std::uint64_t> last_seen(readers_num, 0);

    std::thread writer([&] {
        std::mt19937 random(seed);
        std::uniform_int_distribution<int> add_random(1, 5);
        std::uniform_int_distribution<int> remove_random(0, 3);
        while (running.load()) {
            const Snapshot* state = stack.snapshot();
            Node* top = state->head;
            double old_x = top ? top->data.x : -step;
            std::vector<Position> added;
            int remove = 0;
            if (old_x >= 4.0 - 1e-9) {
                remove = std::max(1, remove_random(random));
            } else {
                remove = remove_random(random);
            }
            Node* base = top;
            for (int i = 0; i < remove && base; ++i) base = base->next;
            double x = base ? base->data.x : -step;
            if (old_x < 4.0 - 1e-9) {
                int room = static_cast<int>((4.0 - x) / step + 1e-9);
                int count = std::min(add_random(random), room);
                for (int i = 0; i < count; ++i) {
                    x += step;
                    added.push_back({x, -x * x + 4.0 * x});
                }
            }
            stack.publish(added, remove);
            Sleep(1);
        }
    });

    std::vector<std::thread> readers;
    for (int id = 0; id < readers_num; ++id) {
        readers.emplace_back([&, id] {
            while (running.load()) {
                const Snapshot* copy = stack.snapshot();
                if (!check_stack(copy->head, step)) ++errors;
                ++checks[id];
                if (copy->version != last_seen[id]) {
                    ++versions_read[id];
                    last_seen[id] = copy->version;
                }
            }
        });
    }

    size_t memory_sum = 0, memory_peak = 0;
    int samples = 0;
    const ULONGLONG start = GetTickCount64();
    while (GetTickCount64() - start < duration_sec * 1000ULL) {
        Sleep(50);
        size_t current = 0;
        if (memory_kb(current)) {
            memory_sum += current;
            memory_peak = std::max(memory_peak, current);
            ++samples;
        }
    }
    running = false;
    writer.join();
    for (auto& reader : readers) reader.join();

    std::cout << "Lock-free stack stress test\nN=" << N << ", h=" << step
              << ", seed=" << seed << ", duration=" << duration_sec << " s\n";
    std::cout << "Versions: " << stack.last_version() << '\n';
    for (int i = 0; i < readers_num; ++i) {
        std::cout << "Reader " << i + 1 << ": " << versions_read[i]
                  << " different versions, " << checks[i] << " checks total\n";
    }
    std::cout << "Consistency errors: " << errors << '\n';
    if (samples) {
        std::cout << "Average memory: " << memory_sum / samples << " KB\nPeak memory: " << memory_peak << " KB\n";
    } else {
        std::cout << "Memory: no successful measurements\n";
    }
    stack.clear();
}
