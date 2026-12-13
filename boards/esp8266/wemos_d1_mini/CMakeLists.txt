add_library(uc_board STATIC
    board.c
)

set_target_properties(uc_board PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS ON
)

target_include_directories(uc_board
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_options(uc_board PRIVATE -Wall -Wextra -Werror)

target_link_libraries(uc_board
    PUBLIC
        uc_headers
    PRIVATE
        uc_driver
)
