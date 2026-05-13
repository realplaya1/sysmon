cmake_minimum_required(VERSION 3.14)
project(SysMon)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

set(JSON_BuildTests OFF CACHE INTERNAL "")
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    webview
    URL https://github.com/webview/webview/archive/refs/heads/master.tar.gz
)
FetchContent_MakeAvailable(webview)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WEBKIT REQUIRED webkit2gtk-4.1) 


add_executable(SysMon src/sysmon.cpp)


target_include_directories(SysMon PRIVATE 
    ${WEBKIT_INCLUDE_DIRS}
    ${webview_SOURCE_DIR}
    ${webview_SOURCE_DIR}/core/include
)

target_link_directories(SysMon PRIVATE ${WEBKIT_LIBRARY_DIRS})

target_link_libraries(SysMon PRIVATE 
    nlohmann_json::nlohmann_json 
    webview::core
    ${WEBKIT_LIBRARIES}
)