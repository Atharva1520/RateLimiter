#include "../include/TokenBucket.h"
#include <algorithm>

TokenBucket::TokenBucket(int capacity, double refillRate)
    : capacity(capacity),
    refillRate(refillRate),
    locks(STRIPES) {
}

void TokenBucket::refill(Bucket& bucket) {
    auto now = Clock::now();
    std::chrono::duration<double> elapsed = now - bucket.lastRefill;

    double tokensToAdd = elapsed.count() * refillRate;
    if (tokensToAdd > 0) {
        bucket.tokens = std::min(
            static_cast<double>(capacity),
            bucket.tokens + tokensToAdd
        );
        bucket.lastRefill = now;
    }
}

bool TokenBucket::allowRequest(const std::string& key) {
    size_t index = std::hash<std::string>{}(key) % STRIPES;
    std::lock_guard<std::mutex> lock(locks[index]);

    auto& bucket = buckets[key];

    // First-time initialization
    if (bucket.lastRefill.time_since_epoch().count() == 0) {
        bucket.tokens = capacity;
        bucket.lastRefill = Clock::now();
    }

    refill(bucket);

    if (bucket.tokens >= 1.0) {
        bucket.tokens -= 1.0;
        return true;
    }

    return false;
}
