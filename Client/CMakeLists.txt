cmake_minimum_required(VERSION 3.20)

project(ArcordClient)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost COMPONENTS asio REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} Qt6::Widgets Boost::asio nlohmann_json::nlohmann_json)