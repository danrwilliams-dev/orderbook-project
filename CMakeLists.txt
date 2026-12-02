cmake_minimum_required(VERSION 3.20)
project(cpp_orderbook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(orderbook src/main.cpp src/book.cpp)
target_include_directories(orderbook PRIVATE include)

add_executable(book_tests src/book.cpp tests/test_book.cpp)
target_include_directories(book_tests PRIVATE include)

