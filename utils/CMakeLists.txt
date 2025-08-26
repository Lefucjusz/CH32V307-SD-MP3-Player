add_library(utils INTERFACE)

target_sources(utils
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/dir.c
        ${CMAKE_CURRENT_LIST_DIR}/list.c
        ${CMAKE_CURRENT_LIST_DIR}/strnatcmp.c
)

target_include_directories(utils
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
)
