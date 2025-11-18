#pragma once

#include "types.h"
#include <cstring>

// 对齐到缓存行(通常64字节)来避免false sharing
struct alignas(64) Order {
    OrderId order_id;      // 8字节
    int32_t symbol_id;     // 4字节 (用ID代替字符串)
    Price price;           // 8字节  
    Quantity quantity;     // 4字节
    Quantity filled;       // 4字节 (已成交数量)
    Side side;             // 1字节
    OrderType type;        // 1字节
    uint64_t timestamp;    // 8字节
    // 总共 8+4+8+4+4+1+1+8 = 38字节，留出填充到64字节
    
    Order() = default;
    
    Order(OrderId id, int32_t sym, Price p, Quantity q, Side s, OrderType t)
        : order_id(id), symbol_id(sym), price(p), quantity(q), 
          filled(0), side(s), type(t), timestamp(0) {}
};