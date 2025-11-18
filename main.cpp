#include "include/matching_engine.h"
#include "include/market_maker.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    std::cout << "=== Micro Options Market Maker Starting ===" << std::endl;
    
    // 初始化引擎
    MatchingEngine engine;
    MarketMaker market_maker(engine, 1); // 交易品种1
    
    // 模拟一些初始订单
    std::cout << "\n--- Submitting Initial Orders ---" << std::endl;
    engine.submit_order(1, Side::BUY, OrderType::LIMIT, 1000000, 1000);
    engine.submit_order(1, Side::SELL, OrderType::LIMIT, 1001000, 1000);
    
    // 运行做市商策略
    std::cout << "\n--- Running Market Maker ---" << std::endl;
    for (int i = 0; i < 5; ++i) {
        market_maker.update_quotes();
        
        // 显示当前市场状态
        std::cout << "Market Data - Best Bid: " << engine.get_best_bid(1)
                  << " Best Ask: " << engine.get_best_ask(1)
                  << " Spread: " << engine.get_spread(1) << std::endl;
                  
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    // 性能统计
    std::cout << "\n--- Performance Statistics ---" << std::endl;
    std::cout << "Order Pool Usage: " << engine.get_pool_usage() << std::endl;
    
    std::cout << "=== Simulation Complete ===" << std::endl;
    return 0;
}