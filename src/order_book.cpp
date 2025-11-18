#include "../include/order_book.h"
#include <algorithm>

bool OrderBook::add_order(Order* order) {
    if (order->symbol_id != symbol_id_) return false;
    
    auto& book = (order->side == Side::BUY) ? bids_ : asks_;
    book[order->price].push_back(order);
    
    return true;
}

bool OrderBook::cancel_order(OrderId order_id) {
    // 在买盘中查找
    for (auto& [price, orders] : bids_) {
        auto it = std::find_if(orders.begin(), orders.end(),
            [order_id](Order* order) { return order->order_id == order_id; });
            
        if (it != orders.end()) {
            orders.erase(it);
            return true;
        }
    }
    
    // 在卖盘中查找
    for (auto& [price, orders] : asks_) {
        auto it = std::find_if(orders.begin(), orders.end(),
            [order_id](Order* order) { return order->order_id == order_id; });
            
        if (it != orders.end()) {
            orders.erase(it);
            return true;
        }
    }
    
    return false;
}