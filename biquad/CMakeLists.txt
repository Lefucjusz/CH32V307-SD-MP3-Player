add_library(biquad INTERFACE)

target_sources(biquad
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/biquad.c
)

target_include_directories(biquad
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
)
