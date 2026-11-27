cmake_minimum_required(VERSION 3.15)

project(minimal_client LANGUAGES CXX)

add_executable(client main.cpp)

target_include_directories(client
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include/
)

target_compile_features(client PRIVATE cxx_std_17)

if(WIN32)
    target_link_libraries(client PRIVATE ws2_32)
else()
    set(THREADS_PREFER_PTHREAD_FLAG ON)
    find_package(Threads REQUIRED)
    target_link_libraries(client PRIVATE Threads::Threads)
endif()
