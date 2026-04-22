#include <mutex>
#include <condition_variable>
#include <queue>
#include <thread>
#include <iostream>

template<typename T>
class TSQueue {
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;
public:
    void push(T val) {
        {
            // to protect a critical section:
            std::unique_lock<std::mutex> lock(mtx);  // acquires the lock
            q.push(val);
            // lock releases automatically when it goes out of scope
        }
        cv.notify_one();  // wake up one thread that is waiting on this condition variable
    }
    T pop(){
        std::unique_lock<std::mutex> lock(mtx);
        // to wait until a condition is true:
        cv.wait(lock, [this]{ return !q.empty(); });
        T val = q.front();
        q.pop();
        return val;
    }
    size_t len() {
        std::unique_lock<std::mutex> lock(mtx);
        return q.size();
    }
};


int main() {
    TSQueue<int> q;

    std::thread producer1([&]{
        for (int i = 0; i < 5; i++) q.push(i);
    });
    std::thread producer2([&]{
        for (int i = 10; i < 15; i++) q.push(i);
    });

    std::thread consumer([&]{
        for (int i = 0; i < 10; i++)
            std::cout << "got: " << q.pop() << "\n";
    });

    producer1.join();
    producer2.join();
    consumer.join();
}