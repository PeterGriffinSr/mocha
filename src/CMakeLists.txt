set(CMAKE_CXX_CLANG_TIDY
    ${CLANG_TIDY_EXE} 
    -checks=-*,readability-*,-modernize-*,bugprone-*
)

add_executable(mocha main.cpp)

install(TARGETS mocha
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
