cmake_minimum_required(VERSION 3.16)
project(zappycoin_core VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(zappycoin_params INTERFACE)
target_include_directories(zappycoin_params INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)
add_executable(zappycoind src/main.cpp)
target_link_libraries(zappycoind PRIVATE zappycoin_params) 
