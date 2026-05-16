#include <mutex>
#include <thread>
#include <string_view>
#include <ranges>
#include <iostream>
#include <future>
#include <cmath>

#include "thread_safe_queue.hpp"
#include "TaskProcessor.hpp"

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
    // 启动后台辅助线程
    std::thread r_worker(render_worker);
    
    // 初始化 promise 和 future 用于阶段 4
    std::promise<std::string> token_promise;
    std::future<std::string> token_future = token_promise.get_future();
    
    std::thread p_worker(pack_and_upload_worker, std::move(token_future));

    // ==================== 阶段 1: std::async ====================
    std::cout << "[Main] 开始异步加载图片元数据...\n";
    // TODO: 使用 std::async 异步执行一个 lambda，返回一个 std::string（比如 "Resolution: 4K"）
    std::future<std::string> meta_future = std::async( [] -> std::string { return "Resolution: 4K"; } );
    
    // 模拟主线程做点别的事
    std::this_thread::sleep_for(std::chrono::milliseconds(200)); 
    std::cout << "[Main] 图片元数据加载完成: " << meta_future.get() << "\n";

    // ==================== 阶段 2: std::packaged_task ====================
    std::vector<std::future<Image>> render_futures;
    
    for (int i = 1; i <= 3; ++i) {
        Image img{i, "Photo_" + std::to_string(i), "Raw"};
        
        // TODO: 创建一个 std::packaged_task，将图片状态修改为 "Processed" 并返回该图片
        std::packaged_task<Image&> task{[&img] -> Image& {
            img.status = "Processed";
            return img;
        }};
        // TODO: 将 task 的 future 存入 render_futures
        std::future<Image> fut = task.get_future();
        render_futures.push_back(std::move(fut));
        // TODO: 将 task 移入 render_task_queue，注意加锁保护 render_mtx
        
    }

    // ==================== 串联阶段 2 与阶段 3 ====================
    // 主线程获取处理后的图片，并投入打包队列
    for (auto& fut : render_futures) {
        Image processed_img = fut.get(); // 获取渲染结果
        std::cout << "[Main] 收到渲染完成的图片: " << processed_img.name << "\n";
        
        // TODO: 将 processed_img 放入 packing_queue
        // TODO: 别忘了加锁 queue_mtx 并通过 queue_cv.notify_one() 或 notify_all() 通知打包线程
    }

    // ==================== 阶段 4: std::promise 触发 ====================
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 模拟主线程去申请 Token 的耗时
    std::cout << "[Main] 成功申请到安全 Token，正在发放给打包线程...\n";
    // TODO: 使用 token_promise 设定值 "SECRET_TOKEN_2026"
    
    // 收尾工作
    {
        std::lock_guard<std::mutex> lock(queue_mtx);
        all_done = true;
    }
    queue_cv.notify_all();

    r_worker.join();
    p_worker.join();
    std::cout << "[Main] 整个流水线执行完毕！\n";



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
