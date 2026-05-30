cmake_minimum_required(VERSION 3.15)
project(BEWindows)  # 修改为你的项目名称

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
elseif(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /permissive-")
endif()


# 引入 engine 目录
set(BOO_ENGINE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/engine)
message(STATUS "BOO_ENGINE_DIR: ${BOO_ENGINE_DIR}")
add_library(BooEngine STATIC IMPORTED)
if(APPLE)
    set_target_properties(BooEngine PROPERTIES
        IMPORTED_LOCATION ${BOO_ENGINE_DIR}/libBooEngine.a
    )
elseif(WIN32)
    set_target_properties(BooEngine PROPERTIES
        IMPORTED_LOCATION_DEBUG ${BOO_ENGINE_DIR}/BooEngined.lib
        IMPORTED_LOCATION_RELEASE ${BOO_ENGINE_DIR}/BooEngine.lib
    )
else()
    message(FATAL_ERROR "Unsupported platform")
endif()


# 包含 Engine 头文件目录（引擎和三方库头文件）
target_include_directories(BooEngine INTERFACE
    ${BOO_ENGINE_DIR}/include
    ${BOO_ENGINE_DIR}/include/libs/fastgltf
    ${BOO_ENGINE_DIR}/include/libs/freetype2
    ${BOO_ENGINE_DIR}/include/libs/glfw
    ${BOO_ENGINE_DIR}/include/libs/miniaudio
    ${BOO_ENGINE_DIR}/include/libs/nlohmann
    ${BOO_ENGINE_DIR}/include/libs/simdjson
    ${BOO_ENGINE_DIR}/include/libs/stb
    ${BOO_ENGINE_DIR}/include/libs/vulkan
)

# 平台相关系统库
if(APPLE)
    find_library(COCOA_LIBRARY     Cocoa      REQUIRED)
    find_library(FOUNDATION_LIBRARY Foundation REQUIRED)
    find_library(APPKIT_LIBRARY    AppKit     REQUIRED)
    find_library(IOKIT_LIBRARY     IOKit      REQUIRED)

    # freetype2 依赖的系统库
    find_package(ZLIB  REQUIRED)
    find_package(BZip2 REQUIRED)
    find_package(PNG   REQUIRED)
    target_link_libraries(BooEngine INTERFACE
        ZLIB::ZLIB
        BZip2::BZip2
        PNG::PNG
        ${IOKIT_LIBRARY}
        ${COCOA_LIBRARY}
        ${FOUNDATION_LIBRARY}
        ${APPKIT_LIBRARY}
        ${BOO_ENGINE_DIR}/freetype2/libfreetype.a
        ${BOO_ENGINE_DIR}/glfw/libglfw3.a
        ${BOO_ENGINE_DIR}/vulkan/lib/libvulkan.1.dylib
        ${BOO_ENGINE_DIR}/vulkan/lib/libshaderc_shared.1.dylib
    )
elseif(WIN32)
    target_link_libraries(BooEngine INTERFACE
        ${BOO_ENGINE_DIR}/freetype2/freetype.lib
        ${BOO_ENGINE_DIR}/glfw/lib-vc2022/glfw3.lib
        # shaderc
        ${BOO_ENGINE_DIR}/vulkan/vulkan-1.lib
        #编译使用lib文件，链接时使用dll文件
        debug ${BOO_ENGINE_DIR}/vulkan/shaderc_sharedd.lib
        optimized ${BOO_ENGINE_DIR}/vulkan/shaderc_shared.lib
    )
else()
    message(FATAL_ERROR "Unsupported platform")
endif()


# -----------------------------------------------
# 收集项目源文件（按需调整）
# -----------------------------------------------
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.h"
    "src/*.hpp"
)
# 创建可执行文件
add_executable(
    ${PROJECT_NAME}
    ${PROJECT_SOURCES}
    app.cpp  # 修改为你的入口文件
)

# 链接 Engine
target_link_libraries(${PROJECT_NAME} PRIVATE BooEngine)
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
# -----------------------------------------------
# 平台相关：资源复制
# -----------------------------------------------
if(APPLE)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMENT "复制 assets 到构建目录"
        COMMAND ${CMAKE_COMMAND} -E copy_directory  ${BOO_ENGINE_DIR}/vulkan/lib "$<TARGET_FILE_DIR:${PROJECT_NAME}>/lib"
        COMMENT "复制 lib 到构建目录"
        COMMAND ${CMAKE_COMMAND} -E copy_directory  ${BOO_ENGINE_DIR}/vulkan/vulkan "$<TARGET_FILE_DIR:${PROJECT_NAME}>/vulkan"
        COMMENT "复制 vulkan 到构建目录"
    )
elseif(WIN32)
    message(STATUS "Configuring for Windows platform")
    # 合并所有源文件
    set(ALL_SOURCES ${PROJECT_SOURCES} app.cpp)
    # ========== 创建源文件分组，保持目录结构 ==========
    # 为每个源文件创建对应的VS过滤器（文件夹）
    foreach(FILE ${ALL_SOURCES})
        # 确保文件路径是完整路径
        if(NOT IS_ABSOLUTE "${FILE}")
            set(FILE "${CMAKE_CURRENT_SOURCE_DIR}/${FILE}")
        endif()
        
        # 获取文件的相对路径
        file(RELATIVE_PATH REL_PATH "${CMAKE_CURRENT_SOURCE_DIR}" "${FILE}")
        # 获取文件所在目录
        get_filename_component(FILE_DIR "${REL_PATH}" DIRECTORY)
        
        # 特殊处理app.cpp，放在根目录
        if("${REL_PATH}" MATCHES "^app\.cpp$")
            set(FILE_DIR "")
        elseif("${FILE_DIR}" STREQUAL "")
            # 其他根目录文件
            set(FILE_DIR "root")
        endif()
        
        # 将文件添加到对应的源文件组
        if("${FILE_DIR}" STREQUAL "")
            # 根目录文件，直接放在项目根级别
            source_group("" FILES "${FILE}")
        else()
            source_group("${FILE_DIR}" FILES "${FILE}")
        endif()
    endforeach()

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMENT "复制 assets 到构建目录"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${BOO_ENGINE_DIR}/vulkan/shaderc_sharedd.dll "$<TARGET_FILE_DIR:${PROJECT_NAME}>/"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${BOO_ENGINE_DIR}/vulkan/shaderc_shared.dll "$<TARGET_FILE_DIR:${PROJECT_NAME}>/"
        COMMENT "复制 vulkan 到构建目录"
    )
    set_target_properties(${PROJECT_NAME} PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
endif()
