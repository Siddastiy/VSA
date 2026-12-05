cmake_minimum_required(VERSION 3.16)
project(vsa CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib CONFIG REQUIRED)

add_executable(VSA main.cpp platform_win.cpp commands.cpp model.cpp)

include(FetchContent)

FetchContent_Declare(
    httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.18.3
)
FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0
)
set(HTTPLIB_USE_NON_BLOCKING_GETADDRINFO OFF)
FetchContent_MakeAvailable(httplib json)

target_link_libraries(VSA PRIVATE raylib)
target_link_libraries(VSA PRIVATE httplib::httplib nlohmann_json::nlohmann_json)

if(WIN32)
    target_link_libraries(VSA PRIVATE ws2_32)
    target_compile_definitions(VSA PRIVATE _WIN32_WINNT=0x0A00)
endif()