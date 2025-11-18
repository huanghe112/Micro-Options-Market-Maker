#pragma once

#include "matching_engine.h"
#include <random>

class MarketMaker {
private:
    MatchingEngine& engine_;
    int32_t symbol_id_;
    Price last_bid_;
    Price last_ask_;
    std::mt19937 rng_;
    
public:
    MarketMaker(MatchingEngine& engine, int32_t symbol_id) 
        : engine_(engine), symbol_id_(symbol_id), last_bid_(0), last_ask_(0),
          rng_(std::random_device{}()) {}
    
    // 做市商核心逻辑：同时报出买卖价
    void update_quotes() {
        Price mid_price = calculate_mid_price();
        if (mid_price == 0) return; // 没有合理的中间价
        
        // 取消旧的报价
        cancel_old_quotes();
        
        // 计算新的买卖价 (中间价上下浮动0.1%)
        Price spread = mid_price / 1000; // 0.1% 价差
        Price new_bid = mid_price - spread;
        Price new_ask = mid_price + spread;
        
        // 提交新的报价
        submit_quote(Side::BUY, new_bid, 100);
        submit_quote(Side::SELL, new_ask, 100);
        
        last_bid_ = new_bid;
        last_ask_ = new_ask;
        
        std::cout << "Market Maker updated quotes: Bid=" << new_bid 
                  << " Ask=" << new_ask << " Mid=" << mid_price << std::endl;
    }
    
private:
    Price calculate_mid_price() const {
        Price bid = engine_.get_best_bid(symbol_id_);
        Price ask = engine_.get_best_ask(symbol_id_);
        
        if (bid > 0 && ask > 0) {
            return (bid + ask) / 2;
        }
        return 1000000; // 默认中间价
    }
    
    void cancel_old_quotes() {
        // 简化实现：在实际系统中需要跟踪自己提交的订单
    }
    
    void submit_quote(Side side, Price price, Quantity quantity) {
        engine_.submit_order(symbol_id_, side, OrderType::LIMIT, price, quantity);
    }
};