#ifndef RATE_LIMITER_H
#define RATE_LIMITER_H

#include <string>

class RateLimiter {
public:
    virtual ~RateLimiter() = default;

    // Returns true if request is allowed
    virtual bool allowRequest(const std::string& key) = 0;
};

#endif
