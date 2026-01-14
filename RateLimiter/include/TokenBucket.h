#ifndef TOKEN_BUCKET_H
#define TOKEN_BUCKET_H

#include "RateLimiter.h"
#include <unordered_map>
#include <mutex>
#include <chrono>
#include <string>
#include <vector>

class TokenBucket : public RateLimiter {
public:
    TokenBucket(int capacity, double refillRate);

    bool allowRequest(const std::string& key) override;

private:
    using Clock = std::chrono::steady_clock;

    struct Bucket {
        double tokens;
        Clock::time_point lastRefill;
    };

    void refill(Bucket& bucket);

    int capacity;
    double refillRate; // tokens per second

    static constexpr int STRIPES = 16;
    std::unordered_map<std::string, Bucket> buckets;
    std::vector<std::mutex> locks;
};

#endif
