FLEX_TARGET(Lexer
    ${CMAKE_CURRENT_SOURCE_DIR}/lexer.l
    ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp
)

add_library(parser STATIC
    ${FLEX_Lexer_OUTPUTS}
)

target_include_directories(parser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(parser PUBLIC common)

set_source_files_properties(${FLEX_Lexer_OUTPUTS} PROPERTIES SKIP_LINTING ON)