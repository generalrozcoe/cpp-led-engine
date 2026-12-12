cmake_minimum_required(VERSION 3.20)
project(Christmas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
FetchContent_Declare(
  httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.46.1
)
FetchContent_MakeAvailable(httplib)

FetchContent_Declare(json URL
https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)
add_executable(Christmas src/main.cpp src/led.cpp src/ws2812.cpp )
target_link_libraries(Christmas PRIVATE httplib::httplib
nlohmann_json::nlohmann_json ws2811)
target_include_directories(Christmas PRIVATE include)
