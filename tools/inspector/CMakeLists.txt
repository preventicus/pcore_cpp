# tools/inspector/CMakeLists.txt
add_executable(proto_inspector
        PcoreInspector.cpp
)

target_include_directories(proto_inspector PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(pcore_inspector PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../include)

find_package(Protobuf REQUIRED)
target_link_libraries(proto_inspector PRIVATE protobuf::libprotobuf)

