#pragma once

#include "order_book.h"
#include "object_pool.h"
#include "types.h"
#include <unordered_map>
#include <atomic>

class MatchingEngine {
private:
    std::unordered_map<int32_t, OrderBook> order_books_;
    ObjectPool<Order> order_pool_;
    std::atomic<OrderId> next_order_id_{1};
    
public:
    MatchingEngine();
    
    // 核心API
    OrderId submit_order(int32_t symbol_id, Side side, OrderType type, 
                        Price price, Quantity quantity);
    
    bool cancel_order(OrderId order_id);
    
    // 获取市场数据
    Price get_best_bid(int32_t symbol_id) const;
    Price get_best_ask(int32_t symbol_id) const;
    Price get_spread(int32_t symbol_id) const;
    
    // 性能统计
    size_t get_pool_usage() const { return order_pool_.used(); }
    
private:
    OrderId generate_order_id() {
        return next_order_id_.fetch_add(1, std::memory_order_relaxed);
    }
    
    OrderBook& get_or_create_order_book(int32_t symbol_id);
};