cmake_minimum_required(VERSION 3.16)
project(paradox2180_frontend C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# LVGL: same version as Infineon's PSOC Edge LVGL example (v9.5.0)
# Downloaded once into build/_deps. Point LVGL_DIR to a local copy to skip it.
# ---------------------------------------------------------------------------
set(LVGL_DIR "" CACHE PATH "Path to a local LVGL v9.5.0 checkout (optional)")
set(LV_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE STRING "" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)

if(LVGL_DIR)
    add_subdirectory(${LVGL_DIR} lvgl)
else()
    include(FetchContent)
    FetchContent_Declare(lvgl
        GIT_REPOSITORY https://github.com/lvgl/lvgl.git
        GIT_TAG v9.5.0
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(lvgl)
endif()
target_include_directories(lvgl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# ---------------------------------------------------------------------------
# The UI itself: this folder is what goes into proj_cm55 on the board
# ---------------------------------------------------------------------------
file(GLOB UI_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/ui/*.c)
# 7" Waveshare (C) 1024x600 instead of the 4.3" 800x480: cmake -DPARADOX_7INCH=ON ..
option(PARADOX_7INCH "Simulate the 7-inch 1024x600 panel" OFF)
if(PARADOX_7INCH)
  add_compile_definitions(UI_7INCH)
endif()

# The board's sound synthesizer (backend/paradox_hw) also plays in the simulator.
set(SYNTH_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../backend/paradox_hw)
set(SIM_COMMON ${CMAKE_CURRENT_SOURCE_DIR}/sim/sim_hal.c ${CMAKE_CURRENT_SOURCE_DIR}/sim/sim_data.c
               ${CMAKE_CURRENT_SOURCE_DIR}/sim/sim_audio.c ${SYNTH_DIR}/p2180_synth.c ${SYNTH_DIR}/p2180_songs.c)
include_directories(${SYNTH_DIR})

if(MSVC)
    set(WARN /W3)
    set(MATH_LIB "")
else()
    set(WARN -Wall -Wextra -Wno-unused-parameter)
    set(MATH_LIB m)
endif()

# ---------------------------------------------------------------------------
# Simulator window (needs SDL2)
# ---------------------------------------------------------------------------
find_package(SDL2 QUIET)
if(SDL2_FOUND)
    target_compile_definitions(lvgl PUBLIC PARADOX_SIM_SDL=1)
    # Link SDL2 itself only. SDL2main is not wanted: sim/main.c has its own
    # main() (SDL_MAIN_HANDLED), and MSYS2's SDL2_LIBRARIES pulls SDL2main in.
    if(TARGET SDL2::SDL2)
        target_link_libraries(lvgl PUBLIC SDL2::SDL2)
    else()
        target_include_directories(lvgl PUBLIC ${SDL2_INCLUDE_DIRS})
        list(REMOVE_ITEM SDL2_LIBRARIES SDL2::SDL2main SDL2main -lSDL2main -mwindows)
        target_link_libraries(lvgl PUBLIC ${SDL2_LIBRARIES})
    endif()

    add_executable(paradox_sim sim/main.c ${UI_SOURCES} ${SIM_COMMON})
    target_link_libraries(paradox_sim PRIVATE lvgl ${MATH_LIB})
    target_compile_options(paradox_sim PRIVATE ${WARN})
    set_target_properties(paradox_sim PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
else()
    message(WARNING "SDL2 not found: only the screenshot tool will be built")
endif()

# ---------------------------------------------------------------------------
# Screenshot tool: renders every screen to .bmp files without a window
# (used for the Hackster write-up). Runs without opening a window.
# ---------------------------------------------------------------------------
option(PARADOX_SCREENSHOTS "Build the headless screenshot tool" ON)
if(PARADOX_SCREENSHOTS)
    add_executable(paradox_screens tools/screens.c ${UI_SOURCES} ${SIM_COMMON})
    target_link_libraries(paradox_screens PRIVATE lvgl ${MATH_LIB})
    target_compile_options(paradox_screens PRIVATE ${WARN})
    set_target_properties(paradox_screens PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
endif()
