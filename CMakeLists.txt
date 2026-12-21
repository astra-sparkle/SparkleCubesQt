cmake_minimum_required(VERSION 3.21)

project(SparkleCubesQt VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Core Gui Qml Quick DBus)

add_executable(sparkle-cubes-qt
    src/main.cpp
    src/shell/ApplicationShell.h
    src/shell/ApplicationShell.cpp
    src/core/Types.h
    src/core/CoreClient.h
    src/core/CoreClient.cpp
    src/core/JsonCodec.h
    src/core/JsonCodec.cpp
    src/core/DbusCoreClient.h
    src/core/DbusCoreClient.cpp
    src/bridge/CoreBridge.h
    src/bridge/CoreBridge.cpp
    src/bridge/ListModels.h
    src/bridge/ListModels.cpp
    src/bridge/Protocol.h
    src/bridge/Protocol.cpp
    src/style/Palette.h
    src/style/Palette.cpp
    src/style/ThemeManager.h
    src/style/ThemeManager.cpp
)

file(GLOB_RECURSE QML_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ui/*.qml"
)
qt_add_resources(sparkle-cubes-qt "ui"
    PREFIX "/"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/src"
    FILES ${QML_FILES}
)

target_include_directories(sparkle-cubes-qt PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_compile_definitions(sparkle-cubes-qt PRIVATE
    SPARKLE_CUBES_QT_VERSION="${PROJECT_VERSION}"
)

target_link_libraries(sparkle-cubes-qt PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::DBus
)

install(TARGETS sparkle-cubes-qt RUNTIME DESTINATION bin)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
