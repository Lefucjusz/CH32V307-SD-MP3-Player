cmake_minimum_required(VERSION 3.22)

# Project name
project(CH32V307_audio_player)

# Language configuration
enable_language(C ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(PROJ_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Executable name
set(EXECUTABLE firmware)

# Linker script
set(LDSCRIPT_PATH ${PROJ_PATH}/CH32V30x.ld)

# Source files
set(SRC_FILES
    ${PROJ_PATH}/main.c
    ${PROJ_PATH}/syscalls.c
)

# Executable
add_executable(${EXECUTABLE} ${SRC_FILES})

# CPU options
set(CPU_OPTIONS
    -march=rv32imafc
    -mabi=ilp32f
)

# Compile options
set(COMPILE_OPTIONS
    ${CPU_OPTIONS}
    -msmall-data-limit=8
    -mno-save-restore
    -fmessage-length=0
    -ffunction-sections
    -fdata-sections
    -fno-common
)

# Compile options
target_compile_options(${EXECUTABLE}
    PRIVATE
        ${COMPILE_OPTIONS}
)

# Set standard CMake build type options
set(CMAKE_C_FLAGS_DEBUG_INIT "-g3 -O0 -Wall -Wextra -DDEBUG")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG_INIT}" CACHE STRING "" FORCE)
set(CMAKE_C_FLAGS_RELEASE_INIT "-O3 -Wall")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE_INIT}" CACHE STRING "" FORCE)
set(CMAKE_C_FLAGS_MINSIZEREL_INIT "-Os -Wall")
set(CMAKE_C_FLAGS_MINSIZEREL "${CMAKE_C_FLAGS_MINSIZEREL_INIT}" CACHE STRING "" FORCE)
set(CMAKE_C_FLAGS_RELWITHDEBINFO_INIT "-O1 -g -Wall")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "${CMAKE_ASM_FLAGS_RELWITHDEBINFO_INIT}" CACHE STRING "" FORCE)

message("Build type: " ${CMAKE_BUILD_TYPE})

# Linker options
target_link_options(${EXECUTABLE}
    PRIVATE
        -T${LDSCRIPT_PATH}
        ${CPU_OPTIONS}
        -nostartfiles
        --specs=nano.specs
        --specs=nosys.specs
        -Wl,--gc-sections
	    -Wl,--print-memory-usage
        -Wl,-Map=${CMAKE_PROJECT_NAME}.map
)

add_subdirectory(biquad)
add_subdirectory(decoder)
add_subdirectory(display)
add_subdirectory(drivers)
add_subdirectory(fatfs)
add_subdirectory(gui)
add_subdirectory(keyboard)
add_subdirectory(player)
add_subdirectory(timer)
add_subdirectory(utils)

target_compile_options(helix_mp3 
    PRIVATE 
        ${COMPILE_OPTIONS}
)

target_link_libraries(${EXECUTABLE}
    PRIVATE
        biquad
        decoder
        display
        drivers
        fatfs
        gui
        keyboard
        player
        timer
        utils
        m
)

# Create binary file for flashing
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${EXECUTABLE}> ${EXECUTABLE}.bin
)
