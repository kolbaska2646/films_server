
cmake_minimum_required(VERSION 4.4)
project(films_server)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        httplib
        GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
        GIT_TAG v0.70.0
)

FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(httplib json)

add_executable(films_server main.cpp)
set_property(TARGET films_server PROPERTY CXX_SCAN_FOR_MODULES OFF)

target_link_libraries(films_server PRIVATE
        httplib::httplib
        nlohmann_json::nlohmann_json
)
if(WIN32)
    target_compile_definitions(films_server PRIVATE
            _WIN32_WINNT=0x0A00
            WIN32_LEAN_AND_MEAN
            NOMINMAX
    )
endif()