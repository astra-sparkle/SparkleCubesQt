find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(test_palette
    test_palette.cpp
    ${CMAKE_SOURCE_DIR}/src/style/Palette.cpp
)
target_include_directories(test_palette PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_palette PRIVATE Qt6::Core Qt6::Gui Qt6::Test)
add_test(NAME palette COMMAND test_palette)

add_executable(test_json_codec
    test_json_codec.cpp
    ${CMAKE_SOURCE_DIR}/src/core/JsonCodec.cpp
)
target_include_directories(test_json_codec PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_json_codec PRIVATE Qt6::Core Qt6::Test)
add_test(NAME json_codec COMMAND test_json_codec)

add_executable(test_bridge
    test_bridge.cpp
    ${CMAKE_SOURCE_DIR}/src/bridge/CoreBridge.h
    ${CMAKE_SOURCE_DIR}/src/bridge/CoreBridge.cpp
    ${CMAKE_SOURCE_DIR}/src/bridge/ListModels.h
    ${CMAKE_SOURCE_DIR}/src/bridge/ListModels.cpp
    ${CMAKE_SOURCE_DIR}/src/bridge/Protocol.h
    ${CMAKE_SOURCE_DIR}/src/bridge/Protocol.cpp
    ${CMAKE_SOURCE_DIR}/src/core/CoreClient.h
    ${CMAKE_SOURCE_DIR}/src/core/CoreClient.cpp
)
target_include_directories(test_bridge PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_bridge PRIVATE Qt6::Core Qt6::Test)
add_test(NAME bridge COMMAND test_bridge)
