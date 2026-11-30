set(CMAKE_CXX_CLANG_TIDY
    ${CLANG_TIDY_EXE}
    -checks=-*,readability-*,-modernize-*,bugprone-*
    -header-filter=*
)

add_subdirectory(common)
add_subdirectory(parser)
add_executable(mocha main.cpp)

target_link_libraries(mocha PRIVATE parser)

install(TARGETS mocha
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
