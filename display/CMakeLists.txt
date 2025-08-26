add_library(display INTERFACE)

target_sources(display
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/display.c
        ${CMAKE_CURRENT_LIST_DIR}/ssd1306.c
        ${CMAKE_CURRENT_LIST_DIR}/ssd1306_fonts.c
)

target_include_directories(display
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
)
