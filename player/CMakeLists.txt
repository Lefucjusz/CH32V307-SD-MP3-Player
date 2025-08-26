add_library(player INTERFACE)

target_sources(player
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/player.c
)

target_include_directories(player
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
)
