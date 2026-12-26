add_library(idx_list_lib STATIC
        ../src/List.cpp
        ../src/Index.cpp
)

target_include_directories(idx_list_lib PUBLIC ../include)