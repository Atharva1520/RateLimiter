#include "../include/TokenBucket.h"
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>

int main() {
    TokenBucket limiter(
        10,   // capacity
        5.0   // refill rate (tokens per second)
    );

    const int THREADS = 100;
    const int REQUESTS_PER_THREAD = 1000;

    std::atomic<int> allowed{ 0 };
    std::atomic<int> rejected{ 0 };

    auto worker = [&](int id) {
        std::string key = "user_" + std::to_string(id % 10);

        for (int i = 0; i < REQUESTS_PER_THREAD; ++i) {
            if (limiter.allowRequest(key)) {
                allowed++;
            }
            else {
                rejected++;
            }
        }
        };

    std::vector<std::thread> threads;
    for (int i = 0; i < THREADS; ++i) {
        threads.emplace_back(worker, i);
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "Allowed  : " << allowed.load() << std::endl;
    std::cout << "Rejected : " << rejected.load() << std::endl;
    std::cout << "Total    : " << allowed + rejected << std::endl;

    return 0;
}
