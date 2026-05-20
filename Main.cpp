#include <mutex>
#include <thread>
#include <future>

#include <string_view>
#include <ranges>
#include <iostream>
#include <cmath>

#include <chrono>
#include <ratio>

#include "thread_safe_queue.hpp"


extern void consumer(thread_safe_queue<int>&);
extern void producer(thread_safe_queue<int>&);


class X {
public:
    X() = default;
    X(const X& x) {
        std::cout << "copy construct" << std::endl;
    }
    X(X&& x) {
        std::cout << "move construct" << std::endl;
    }


    void task(const std::string& str) {
        std::cout << str << std::endl;
    }
};



int main() {

    std::chrono::duration<float, std::ratio<60, 1>> dut_minute_float{std::chrono::duration<float, std::ratio<60, 1>>(5.0)};
    std::cout << dut_minute_float.count() << std::endl;

    std::chrono::time_point<std::chrono::steady_clock, std::chrono::duration<long, std::ratio<1, 1>>> start_point{std::chrono::high_resolution_clock::now()};

    




// //方法三
//     std::promise<long long> pr;
//     std::future<long long> fut = pr.get_future();
//     std::jthread jt2 {
//         [&pr](int a, int b) {
//             if (a + b > INT_MAX) {
//                 throw std::out_of_range("error");
//             }
//             pr.set_value(a + b);
//         },
//         10, INT_MAX
//     };

// //方法二
//     std::packaged_task<long long(int, int)> tk{ [](int n1, int n2) -> long long { return std::pow(n1, n2); } };
//     std::future<long long> ft = tk.get_future();
//     std::jthread jt1{std::move(tk), 10, 2};

//     std::cout << ft.get() << std::endl;


// //方法一
//     X x;
//     std::future<void> f1 = std::async(std::launch::async, &X::task, x, "abc");
//     std::future<void> f2 = std::async(&X::task, &x, "abc");
//     std::future<void> f3 = std::async(&X::task, std::ref(x), "abc");

    // thread_safe_queue<int> test_tsq;
    
    // std::thread tp{producer, std::ref(test_tsq)};
    // std::thread tc{consumer, std::ref(test_tsq)};

    // tp.join(), tc.join();

    return 0;
}
