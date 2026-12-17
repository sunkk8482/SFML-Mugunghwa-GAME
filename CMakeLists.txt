cmake_minimum_required(VERSION 3.16)
project(mugunghwa LANGUAGES CXX)

find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

add_executable(mugunghwa src/main.cpp src/Game.cpp)
target_include_directories(mugunghwa PRIVATE include)
target_compile_features(mugunghwa PRIVATE cxx_std_17)
target_link_libraries(mugunghwa PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)

if(MSVC)
    target_compile_options(mugunghwa PRIVATE /W4 /permissive-)
else()
    target_compile_options(mugunghwa PRIVATE -Wall -Wextra -Wpedantic)
endif()
