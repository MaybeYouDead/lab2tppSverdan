cmake_minimum_required(VERSION 3.20)
project(Lab2WinAPI LANGUAGES CXX)

add_executable(Graph WIN32 graph.cpp)
add_executable(Lighthouse WIN32 lighthouse.cpp)

foreach(target IN ITEMS Graph Lighthouse)
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_link_libraries(${target} PRIVATE user32 gdi32)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    endif()
endforeach()
