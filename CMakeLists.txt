cmake_minimum_required(VERSION 3.16)
project(cpp_limit_order_book VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpp-limit-order-book
    src/main.cpp
    src/order.cpp
    src/order_book.cpp
    src/matching_engine.cpp
    src/trade.cpp
)

target_include_directories(cpp-limit-order-book PRIVATE src)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(cpp-limit-order-book PRIVATE -Wall -Wextra -Wpedantic -Werror)
elseif(MSVC)
    target_compile_options(cpp-limit-order-book PRIVATE /W4 /WX)
endif()
