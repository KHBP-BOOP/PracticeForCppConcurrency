//单参数构造函数 声明中写出explict，实现无需
//未考虑amount < 0的异常情况


#include "Class.h"
#include <stdexcept>
#include "thread_safe_queue.hpp"

Account::Account(int initial_balance) :balance(initial_balance) {}

void Account::deposit(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("error");
    }
    std::lock_guard<std::mutex> l{mtx};
    balance += amount;
}

bool Account::withdraw(int amount) {
    std::lock_guard<std::mutex> l{mtx};
    if (balance < amount) {
        return false;
    }
    balance -= amount;
    return true;
}

int Account::get_balance() const {
    std::scoped_lock sl{mtx};
    return balance;
}



bool transfer(Account& from, Account& to, int amount) {
    std::scoped_lock<std::mutex, std::mutex> sl(from.mtx, to.mtx);
    if (from.get_balance() < amount) {
        return false;
    }

    from.withdraw(amount);
    to.deposit(amount);
    return true;
}


void producer(thread_safe_queue<int>& q) {
    for (int i = 0; i < 5; ++i) {
        q.push(i);
    }
}

void consumer(thread_safe_queue<int>& q) {
    for (int i = 0; i < 5; ++i) {
        int value{};
        q.wait_pop(value);
    }
}


