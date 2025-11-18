cmake_minimum_required(VERSION 3.15)
project(Micro_Options_Market_Maker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 编译器优化标志
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -mtune=native")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g")
endif()

# 添加可执行文件
add_executable(Micro_Options_Market_Maker
    main.cpp
    src/order_book.cpp
    src/matching_engine.cpp
)

target_include_directories(Micro_Options_Market_Maker PRIVATE include)