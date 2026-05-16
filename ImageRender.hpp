#include <queue>
#include <vector>

#include <mutex>
#include <condition_variable>
#include <future>
#include <string>

#include <iostream>
#include <chrono>

struct Image {
    int id;
    std::string name;
    std::string status;
};

class ImageRender {
private:
    std::queue<Image> packing_queue;
std::mutex queue_mtx;
std::condition_variable queue_cv;
bool all_done = false; // 结束标记

};

