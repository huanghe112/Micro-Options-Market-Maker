#include "../include/matching_engine.h"
#include <iostream>

MatchingEngine::MatchingEngine() {
    // 初始化一些常用的symbol
    order_books_.emplace(1, OrderBook(1)); // 假设symbol_id=1是主要交易品种
}

OrderId MatchingEngine::submit_order(int32_t symbol_id, Side side, OrderType type, 
                                   Price price, Quantity quantity) {
    OrderId order_id = generate_order_id();
    Order* order = order_pool_.acquire();
    
    if (!order) {
        std::cerr << "Order pool exhausted!" << std::endl;
        return 0;
    }
    
    // 初始化订单
    *order = Order(order_id, symbol_id, price, quantity, side, type);
    
    // 添加到订单簿
    OrderBook& book = get_or_create_order_book(symbol_id);
    if (!book.add_order(order)) {
        return 0;
    }
    
    std::cout << "Order submitted: " << order_id 
              << " Symbol: " << symbol_id
              << " Side: " << (side == Side::BUY ? "BUY" : "SELL")
              << " Price: " << price 
              << " Quantity: " << quantity << std::endl;
    
    return order_id;
}

bool MatchingEngine::cancel_order(OrderId order_id) {
    // 简化实现：遍历所有订单簿
    for (auto& [symbol_id, book] : order_books_) {
        if (book.cancel_order(order_id)) {
            std::cout << "Order cancelled: " << order_id << std::endl;
            return true;
        }
    }
    return false;
}

OrderBook& MatchingEngine::get_or_create_order_book(int32_t symbol_id) {
    auto it = order_books_.find(symbol_id);
    if (it == order_books_.end()) {
        it = order_books_.emplace(symbol_id, OrderBook(symbol_id)).first;
    }
    return it->second;
}

Price MatchingEngine::get_best_bid(int32_t symbol_id) const {
    auto it = order_books_.find(symbol_id);
    return (it != order_books_.end()) ? it->second.best_bid() : 0;
}

Price MatchingEngine::get_best_ask(int32_t symbol_id) const {
    auto it = order_books_.find(symbol_id);
    return (it != order_books_.end()) ? it->second.best_ask() : 0;
}

Price MatchingEngine::get_spread(int32_t symbol_id) const {
    auto it = order_books_.find(symbol_id);
    return (it != order_books_.end()) ? it->second.spread() : 0;
}