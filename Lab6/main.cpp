#include <chrono>
#include <coroutine>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <thread>

struct Task {
    struct promise_type {
        int current_value = 0;
        Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int value) { current_value = value; return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };
    std::coroutine_handle<promise_type> handle;
    explicit Task(std::coroutine_handle<promise_type> h) : handle(h) {}
    Task(const Task&) = delete;
    Task(Task&& other) noexcept : handle(other.handle) { other.handle = nullptr; }
    ~Task() { if (handle) handle.destroy(); }
    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int value() const { return handle.promise().current_value; }
};

Task long_computation(int steps) {
    for (int i = 1; i <= steps; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        co_yield i;
    }
}

void print_progress(int current, int total, std::string_view name) {
    const size_t width = name.size() * 5;
    const size_t filled = static_cast<size_t>(current) * width / total;
    const double percent = 100.0 * current / total;
    std::string bar(width, ' ');
    for (size_t i = 0; i < filled; ++i) bar[i] = name[i % name.size()];
    std::cout << "\r[" << bar << "] " << std::setw(5)
              << std::fixed << std::setprecision(1) << percent << "%";
    std::cout.flush();
}

int main(int argc, char* argv[]) {
    const std::string_view name = argc > 1 ? argv[1] : "ZAKHAR";
    if (name.empty()) {
        std::cerr << "Name must not be empty.\n";
        return 1;
    }
    auto show_number = [](int number) -> Task {
        std::cout << "My number: " << number << '\n';
        co_return;
    };
    auto first = show_number(2411);
    first.resume();
    const int total_steps = 30;
    auto coro = long_computation(total_steps);
    while (!coro.done()) {
        coro.resume();
        if (coro.done()) break;
        print_progress(coro.value(), total_steps, name);
    }
    std::cout << "\nDONE\n";
}
