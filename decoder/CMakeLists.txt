add_library(decoder INTERFACE)

add_subdirectory(decoder_mp3/Helix-MP3-Decoder)

target_link_libraries(decoder 
    INTERFACE
        helix_mp3
)

target_sources(decoder
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/decoder_flac/decoder_flac.c
        ${CMAKE_CURRENT_LIST_DIR}/decoder_mp3/decoder_mp3.c
        ${CMAKE_CURRENT_LIST_DIR}/decoder_wav/decoder_wav.c
        ${CMAKE_CURRENT_LIST_DIR}/decoder.c
)

target_include_directories(decoder
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/decoder_flac
        ${CMAKE_CURRENT_LIST_DIR}/decoder_mp3
        ${CMAKE_CURRENT_LIST_DIR}/decoder_wav
)
