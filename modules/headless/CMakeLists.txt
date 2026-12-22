cmake_minimum_required(VERSION 3.31)
project(tfw-ui-headless VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
set(FETCHCONTENT_QUIET OFF)

if (NOT TARGET fmt)
    FetchContent_Declare(
            fmt
            GIT_REPOSITORY https://github.com/fmtlib/fmt
            GIT_TAG 12.1.0
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(fmt)
endif ()

set(FILES
        src/HeadlessUserInterface.cpp
        include/TestFramework/ui/headless/HeadlessUserInterface.h
        include/TestFramework/ui/headless/loggers/ConsoleTestLogger.h
)

add_library(tfw-ui-headless ${FILES})
add_library(tfw-ui-headless_static STATIC ${FILES})
add_library(tfw-ui-headless_shared SHARED ${FILES})

add_library(tfw::ui::headless ALIAS tfw-ui-headless)
add_library(tfw::ui::headless::static ALIAS tfw-ui-headless_static)
add_library(tfw::ui::headless::shared ALIAS tfw-ui-headless_shared)

foreach (lib tfw-ui-headless tfw-ui-headless_static tfw-ui-headless_shared)
    target_include_directories(${lib}
            PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )

    target_link_libraries(${lib}
            PRIVATE tfw
            PUBLIC fmt::fmt
    )
endforeach ()