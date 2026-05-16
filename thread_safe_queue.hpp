#include <queue>
#include <stdexcept>
#include <condition_variable>
#include <memory>


template<typename T>
class thread_safe_queue {
private:
    mutable std::mutex mtx;
    std::queue<T> data_queue;
    std::condition_variable data_cond;

public:
    thread_safe_queue& operator=(const thread_safe_queue& tsq) = delete;

    thread_safe_queue() = default;

    thread_safe_queue(const thread_safe_queue& tsq) {

        std::lock_guard<std::mutex> l{mtx};
        this -> data_queue = tsq.data_queue;
    }

    void push(T value) {
        {
            std::lock_guard<std::mutex> l{mtx};
            data_queue.push(value);
        }
        data_cond.notify_one();
    }

    void wait_pop(int& desti) {
        std::unique_lock l{mtx};
        data_cond.wait(l, [this]{ return !data_queue.empty(); });
        desti = data_queue.front();
        data_queue.pop();
    }

    std::shared_ptr<T> wait_pop() {
        std::unique_lock l{mtx};
        data_cond.wait(l, [this]{ return !data_queue.empty(); });
        std::shared_ptr<T> ret = std::make_shared<T>(data_queue.front());
        data_queue.pop();

        return ret;
    }

    bool try_pop(int & desti) {
        std::lock_guard l{mtx};
        if (data_queue.empty()) {
            return false;
        }
        desti = data_queue.front();
        data_queue.pop();
        return true;
    }

    std::shared_ptr<T> try_pop() {
        std::lock_guard l{mtx};
        if (data_queue.empty()) {
            return std::shared_ptr<T>();
        }
        std::shared_ptr<T> ret = std::make_shared<T>(data_queue.front());
        data_queue.pop();

        return ret;
    }

    bool empty() {
        std::lock_guard l{mtx};
        return data_queue.empty();
    }



    

};