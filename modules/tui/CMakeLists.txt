cmake_minimum_required(VERSION 3.31)
project(tfw-ui-tui VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
set(FETCHCONTENT_QUIET OFF)

if (NOT TARGET ftxui::screen)
    FetchContent_Declare(ftxui
            GIT_REPOSITORY https://github.com/arthursonzogni/ftxui.git
            GIT_TAG v6.1.9
            GIT_PROGRESS TRUE
            GIT_SHALLOW TRUE
            EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(ftxui)
endif ()

if (NOT TARGET fmt)
    FetchContent_Declare(
            fmt
            GIT_REPOSITORY https://github.com/fmtlib/fmt
            GIT_TAG 12.1.0
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(fmt)
endif ()

add_subdirectory(lib/ftxui-extensions)

set(FILES
        src/Tui.cpp
        include/TestFramework/ui/tui/TerminalUserInterface.h
        include/TestFramework/ui/tui/util/ColorUtil.h
        src/components/TestButton.cpp
        include/TestFramework/ui/tui/components/TestButton.h
        src/components/TestListComponent.cpp
        include/TestFramework/ui/tui/components/TestListComponent.h
        src/components/TestStatusComponent.cpp
        include/TestFramework/ui/tui/components/TestStatusComponent.h
        include/TestFramework/ui/tui/loggers/TuiTestLogger.h
)

add_library(tfw-ui-tui ${FILES})
add_library(tfw-ui-tui_static STATIC ${FILES})
add_library(tfw-ui-tui_shared SHARED ${FILES})

add_library(tfw::ui::tui ALIAS tfw-ui-tui)
add_library(tfw::ui::tui::static ALIAS tfw-ui-tui_static)
add_library(tfw::ui::tui::shared ALIAS tfw-ui-tui_shared)

foreach (lib tfw-ui-tui tfw-ui-tui_static tfw-ui-tui_shared)
    target_include_directories(${lib}
            PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )

    target_link_libraries(${lib}
            PRIVATE tfw
            PUBLIC fmt::fmt
            PUBLIC ftxui::screen
            PUBLIC ftxui::dom
            PUBLIC ftxui::component
            PUBLIC ftxui::extensions
    )
endforeach ()