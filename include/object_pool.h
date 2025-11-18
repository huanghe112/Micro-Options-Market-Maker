#pragma once

#include <vector>
#include <atomic>
#include <cassert>

template<typename T, size_t PoolSize = 100000>
class ObjectPool {
private:
    std::vector<T> pool_;
    std::atomic<size_t> next_index_;
    
public:
    ObjectPool() : pool_(PoolSize), next_index_(0) {}
    
    // 获取对象 - 无锁操作
    T* acquire() {
        size_t index = next_index_.fetch_add(1, std::memory_order_relaxed);
        if (index >= PoolSize) {
            // 在生产环境中应该有更复杂的处理
            return nullptr;
        }
        return &pool_[index];
    }
    
    // 重置池 (用于测试和重置)
    void reset() {
        next_index_.store(0, std::memory_order_relaxed);
    }
    
    size_t size() const { return PoolSize; }
    size_t used() const { return next_index_.load(std::memory_order_relaxed); }
};