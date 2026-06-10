cmake_minimum_required(VERSION 3.20)
project(OptionsStrategyBacktester CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(backtester_lib
    src/OHLCV.cpp
    src/StraddleStrategy.cpp
    src/Portfolio.cpp
    src/Backtester.cpp
    src/Performance.cpp
)
target_include_directories(backtester_lib PUBLIC src/)
target_link_libraries(backtester_lib PUBLIC math_lib)

add_library(math_lib
    math/blackScholes.cpp
    math/Greeks.cpp
)
target_include_directories(math_lib PUBLIC math/)

add_executable(backtester src/main.cpp)
target_link_libraries(backtester PRIVATE backtester_lib)

enable_testing()
add_subdirectory(tests)