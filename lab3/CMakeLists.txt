add_executable(lab3)

target_sources(lab3
    PRIVATE
        src/main.cpp
)

target_sources(lab3
    PRIVATE FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
        utils/stats.cppm
        utils/linked_list.cppm
        utils/insertion_sort.cppm
        utils/shell_sort.cppm
        utils/merge_sort.cppm
)

target_compile_features(lab3 PRIVATE cxx_std_23)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(lab3 PRIVATE -Wall -Wconversion -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(lab3 PRIVATE /W4)
endif()