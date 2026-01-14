# Rate Limiter in C++ (Token Bucket Algorithm)

A production-style **Rate Limiter implementation in C++** using the **Token Bucket algorithm**.
This project is designed to demonstrate **backend systems concepts**, **thread safety**, and
**high-concurrency handling**.

The implementation is intentionally kept simple, correct, and extensible, making it easy to
port to Java or integrate into real backend services.

---

## 🚀 Features

- Token Bucket rate limiting algorithm
- Per-key isolation (user / IP / API key)
- Thread-safe implementation
- Lock striping for multi-key scalability
- Supports burst traffic
- Deterministic and predictable behavior
- Stress-tested with 100 concurrent threads
- Clean header/source separation

---

## 🧠 Core Concepts Used

- Token Bucket algorithm
- std::mutex & lock striping
- std::unordered_map
- std::chrono::steady_clock
- Atomic counters for testing
- High-concurrency design patterns

---
## ⚙️ Design Overview

### Token Bucket Algorithm

- Each key has a bucket with a fixed capacity
- Tokens are refilled at a fixed rate (tokens/sec)
- Each request consumes one token
- If no token is available → request is rejected

This algorithm allows **short bursts** while enforcing a **long-term average rate**.

---

## 🔒 Thread Safety & Concurrency

### Lock Striping Strategy

Instead of using a single global mutex, the implementation uses **lock striping**:

- A fixed number of mutexes (stripes)
- Each key hashes to a specific mutex
- Requests for different keys can proceed in parallel

This significantly reduces contention under high concurrency.

---

## 🧪 Stress Testing

The project includes a stress test with:

- **100 threads**
- **1000 requests per thread**
- **10 unique keys**

The test validates:
- Thread safety
- Correct rate limiting
- No crashes or deadlocks
- Proper allow/reject behavior

---
