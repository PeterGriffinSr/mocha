add_library(common STATIC
    diagnostic.cpp
    source.cpp
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
