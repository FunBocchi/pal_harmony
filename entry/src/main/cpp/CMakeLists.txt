# the minimum version of CMake.
cmake_minimum_required(VERSION 3.4.1)
project(drawing_test)

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include)

add_library(entry SHARED
    napi_init.cpp
    samples/sample_xcomponent.cpp
    plugin/plugin_manager.cpp
    palcommon.cpp
    My_SDL.cpp
    video.cpp
    main_test.cpp
    util.cpp
    ui.cpp
    palette.cpp
    jy1.cpp
    fight.cpp
    global.cpp
    input.cpp
    uigame.cpp
    text.cpp
    font.cpp
    my_avplayer.cpp
    scene.cpp
    res.cpp
    map.cpp
    battle.cpp
    uibattle.cpp
    sound.cpp
    script.cpp
    play.cpp
    itemmenu.cpp
    magicmenu.cpp
    enemy.cpp
    rngplay.cpp
    ending.cpp getopt.cpp game.cpp)
find_library(
    hilog-lib
    hilog_ndk.z
)
target_link_libraries(entry PUBLIC ${hilog-lib})
target_link_libraries(entry PUBLIC libace_napi.z.so
                                    libuv.so
                                    libffrt.z.so
                                    libnative_drawing.so
                                    libnative_window.so
                                    libace_ndk.z.so
                                    librawfile.z.so
                                    libavplayer.so
                                    libnative_media_core.so
                                    )