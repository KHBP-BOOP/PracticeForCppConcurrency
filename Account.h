#pragma once

#include <mutex>
#include <chrono>
#include <condition_variable>

class Account {
public:
    friend bool transfer(Account& from, Account& to, int amount);

    explicit Account(int initial_balance = 0);
    void deposit(int amount);            // 存款，使用 lock_guard
    bool withdraw(int amount);           // 取款（普通），使用 lock_guard
    bool try_withdraw(int amount, std::chrono::milliseconds timeout); // 限时取款，使用 unique_lock
    int get_balance() const;             // 查询余额（注意：读操作也要加锁）
private:
    mutable std::mutex mtx;              // 互斥量，mutable 允许 const 方法加锁
    int balance;
    std::condition_variable cv_balance;

};

// 从 from 账户转账 amount 到 to 账户，使用 scoped_lock 同时锁定两个互斥量
bool transfer(Account& from, Account& to, int amount);

