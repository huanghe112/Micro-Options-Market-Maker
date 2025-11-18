#pragma once

#include "order.h"
#include "types.h"
#include <map>
#include <vector>

class OrderBook {
private:
    std::map<Price, std::vector<Order*>, std::greater<Price>> bids_; // 买盘，价格降序
    std::map<Price, std::vector<Order*>> asks_; // 卖盘，价格升序
    int32_t symbol_id_;
    
public:
    explicit OrderBook(int32_t symbol_id) : symbol_id_(symbol_id) {}
    
    // 添加订单
    bool add_order(Order* order);
    
    // 取消订单
    bool cancel_order(OrderId order_id);
    
    // 获取最优买价
    Price best_bid() const {
        return bids_.empty() ? 0 : bids_.begin()->first;
    }
    
    // 获取最优卖价  
    Price best_ask() const {
        return asks_.empty() ? 0 : asks_.begin()->first;
    }
    
    // 获取买卖价差
    Price spread() const {
        Price bid = best_bid();
        Price ask = best_ask();
        return (bid > 0 && ask > 0) ? ask - bid : 0;
    }
};