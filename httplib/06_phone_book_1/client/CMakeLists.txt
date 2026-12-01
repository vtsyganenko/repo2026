cmake_minimum_required(VERSION 3.15)

project(minimal_client LANGUAGES CXX)

set(SOURCES
    main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/logger.cpp
)

add_executable(client ${SOURCES})

target_include_directories(client
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/../include/httplib
        ${CMAKE_CURRENT_SOURCE_DIR}/../include/nlohmann
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/
)

target_compile_features(client PRIVATE cxx_std_17)

if(WIN32)
    target_link_libraries(client PRIVATE ws2_32)
else()
    set(THREADS_PREFER_PTHREAD_FLAG ON)
    find_package(Threads REQUIRED)
    target_link_libraries(client PRIVATE Threads::Threads)
endif()
