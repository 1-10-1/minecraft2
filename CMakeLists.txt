cmake_policy(SET "CMP0048" NEW)

project("minecraft" VERSION "1.0.0" LANGUAGES C CXX)

cmake_minimum_required(VERSION 3.19)

add_subdirectory(lib)
add_subdirectory(src)
