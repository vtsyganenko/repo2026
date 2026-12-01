cmake_minimum_required(VERSION 3.15)

project(minimal_server LANGUAGES CXX)

set(SOURCES
    main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/logger.cpp
)
add_executable(server ${SOURCES})

target_include_directories(server
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/../include/httplib
        ${CMAKE_CURRENT_SOURCE_DIR}/../include/nlohmann
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/
)

target_compile_features(server PRIVATE cxx_std_17)

if(WIN32)
    target_link_libraries(server PRIVATE ws2_32)
else()
    set(THREADS_PREFER_PTHREAD_FLAG ON)
    find_package(Threads REQUIRED)
    target_link_libraries(server PRIVATE Threads::Threads)
endif()
