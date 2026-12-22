cmake_minimum_required(VERSION 3.31)
project(tfw VERSION 1.2.3)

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

if (NOT TARGET argum::argum)
    FetchContent_Declare(argum
            GIT_REPOSITORY https://github.com/gershnik/argum
            GIT_TAG v2.8
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(argum)
endif ()

set(FILES
        include/TestFramework/test/result/TestResult.h
        include/TestFramework/test/tests/ComparableTest.h
        include/TestFramework/test/tests/Test.h
        src/test/util/ChronoWatch.cpp
        include/TestFramework/test/util/ChronoWatch.h
        include/TestFramework/test/logging/loggers/ITestLogger.h
        src/TestFramework.cpp
        include/TestFramework/TestFramework.h
        include/TestFramework/test/exception/TestFailedException.h
        include/TestFramework/ui/IPostable.h
        include/TestFramework/ui/IUserInterface.h
        src/ui/IUserInterface.cpp
        include/TestFramework/ui/Event.h
        src/ui/util/UserInterfaceRegistry.cpp
        include/TestFramework/ui/util/UserInterfaceRegistry.h
        include/TestFramework/test/logging/ITestLoggerProvider.h
        src/integration/ArgumIntegration.cpp
        include/TestFramework/integration/ArgumIntegration.h
        include/TestFramework/test/TestManager.h
        src/test/TestManager.cpp
        include/TestFramework/test/tests/AbstractTest.h
        src/test/tests/AbstractTest.cpp
        include/TestFramework/test/suite/ITestSuite.h
)

add_subdirectory(tests)
add_subdirectory(modules)

add_library(tfw ${FILES})
add_library(tfw_static STATIC ${FILES})
add_library(tfw_shared SHARED ${FILES})

foreach (lib tfw tfw_static tfw_shared)
    target_include_directories(${lib}
            PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )

    target_link_libraries(${lib}
            PRIVATE argum::argum
            PUBLIC fmt::fmt
    )
endforeach ()