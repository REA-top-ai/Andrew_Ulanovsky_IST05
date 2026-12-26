cmake_minimum_required(VERSION 3.28)
project(idx_lst LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(lib)

add_executable(list_builder src/list_builder.cpp)
target_link_libraries(list_builder PRIVATE idx_list_lib)

add_executable(deduplicate_list src/deduplicate_list.cpp)

target_link_libraries(deduplicate_list PRIVATE idx_list_lib)


add_executable(index_builder src/index_builder.cpp)
target_link_libraries(index_builder PRIVATE idx_list_lib)


add_executable(index_search src/index_search.cpp)
target_link_libraries(index_search PRIVATE idx_list_lib)