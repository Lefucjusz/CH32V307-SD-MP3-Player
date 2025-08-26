add_library(keyboard INTERFACE)

target_sources(keyboard
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/keyboard.c
)

target_include_directories(keyboard
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
)
