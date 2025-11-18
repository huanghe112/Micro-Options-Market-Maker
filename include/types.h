#pragma once

#include <cstdint>
#include <atomic>

// 使用固定宽度整数确保跨平台一致性
using Price = int64_t;      // 价格使用定点数(避免浮点精度问题)
using Quantity = int32_t;   // 数量
using OrderId = uint64_t;   // 订单ID
using Timestamp = uint64_t; // 时间戳(纳秒)

// 交易方向
enum class Side : uint8_t {
    BUY = 0,
    SELL = 1
};

// 订单类型  
enum class OrderType : uint8_t {
    LIMIT = 0,
    MARKET = 1
};