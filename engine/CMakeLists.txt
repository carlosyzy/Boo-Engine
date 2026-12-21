# -----------------------------------------------
# 收集源文件
# -----------------------------------------------
file(GLOB_RECURSE ENGINE_CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.cpp"
)
file(GLOB_RECURSE ENGINE_LIB_NLOHMANN_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/include/nlohmann/*.cpp"
)
file(GLOB_RECURSE ENGINE_LIB_STB_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/include/stb/*.cpp"
)
file(GLOB_RECURSE ENGINE_LIB_TINYXML2_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/include/tinyxml2/*.cpp"
)
file(GLOB_RECURSE ENGINE_LIB_TINYGLTF_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/include/tinygltf/*.c"
)


# -----------------------------------------------
# 创建静态库
# -----------------------------------------------
set(ENGINE_SOURCES
    ${ENGINE_CORE_SOURCES}
    ${ENGINE_LIB_NLOHMANN_SOURCES}
    ${ENGINE_LIB_STB_SOURCES}
    ${ENGINE_LIB_TINYXML2_SOURCES}
    ${ENGINE_LIB_TINYGLTF_SOURCES}
    ${ENGINE_LIB_SPINE_SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/boo.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/engine.cpp"
)
add_library(Engine STATIC ${ENGINE_SOURCES})
# 自定义输出文件名：libBooEngine.a / BooEngine.lib
set_target_properties(Engine PROPERTIES OUTPUT_NAME "BooEngine")
# Debug 版本添加 d 后缀
set_target_properties(Engine PROPERTIES DEBUG_POSTFIX "d")
# -----------------------------------------------
# 引擎自身头文件路径
# -----------------------------------------------
target_include_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

if(WIN32)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
        # MinGW、原生Clang等都走这里
        message(STATUS "Windows MinGW/Clang compiler")
    elseif(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
        # MSVC 或 clang-cl 走这里
        # 收集当前目录的 .cpp 文件（不递归）
        message(STATUS "Windows MSVC compiler")
        # 收集当前目录的 .cpp 文件（不递归）
        file(GLOB ENGINE_SOURCES_ROOT CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
        )
        file(GLOB_RECURSE ENGINE_SOURCES_SUB CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
        )
        set(ENGINE_ALL_SOURCES ${ENGINE_SOURCES_ROOT} ${ENGINE_SOURCES_SUB})
        # 【新增】将所有头文件添加到 target 用于显示
        target_sources(Engine PRIVATE ${ENGINE_ALL_SOURCES})
        # ========== 创建源文件分组，保持目录结构 ==========
        # 为每个源文件创建对应的VS过滤器（文件夹）
        foreach(FILE ${ENGINE_ALL_SOURCES})
            file(RELATIVE_PATH REL_PATH "${CMAKE_CURRENT_SOURCE_DIR}" "${FILE}")
            get_filename_component(FILE_DIR "${REL_PATH}" DIRECTORY)
            
            if(FILE_DIR)
                string(REPLACE "\\" "/" GROUP_NAME "${FILE_DIR}")
                source_group("${GROUP_NAME}" FILES "${FILE}")
            else()
                # 关键：使用空字符串，文件就会出现在项目根目录
                source_group("" FILES "${FILE}")
            endif()
        endforeach()
    endif()
endif()

# -----------------------------------------------
# Volk 配置
# -----------------------------------------------
if(ANDROID)
    # Android 平台
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_ANDROID_KHR)
    target_compile_definitions(Engine PRIVATE VK_USE_PLATFORM_ANDROID_KHR)
elseif(WIN32)
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_WIN32_KHR)
    target_compile_definitions(Engine PRIVATE VK_USE_PLATFORM_WIN32_KHR)
elseif(UNIX AND NOT APPLE)
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_XLIB_KHR)
elseif(APPLE)
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_MACOS_MVK)
endif()

# -----------------------------------------------
# 三方库头文件路径（跨平台统一 include/）
# -----------------------------------------------
target_include_directories(Engine BEFORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/ffmpeg
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/freetype2
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/glfw
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/miniaudio
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/nlohmann
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/stb
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/tinygltf
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/tinyxml2
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/vulkan
)

# -----------------------------------------------
# 平台相关链接库
# -----------------------------------------------
if(APPLE)
    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    find_library(FOUNDATION_LIBRARY Foundation REQUIRED)
    find_library(APPKIT_LIBRARY AppKit REQUIRED)
    find_library(IOKit_Library IOKit REQUIRED)

  
    # # freetype 依赖的系统库
    # find_package(ZLIB REQUIRED)
    # find_package(BZip2 REQUIRED)
    # find_package(PNG REQUIRED)
    # message(STATUS "apple platform glfw3 path: ${CMAKE_CURRENT_SOURCE_DIR}/engine/libs/glfw/mac/lib/libglfw3.a")
    # 库链接
    target_link_libraries(Engine PRIVATE
        # ZLIB::ZLIB
        # BZip2::BZip2
        # PNG::PNG
        ${IOKit_Library}
        ${COCOA_LIBRARY}
        ${FOUNDATION_LIBRARY}
        ${APPKIT_LIBRARY}
        "-liconv"
        "-lz"
        "-lbz2"
        "-lm"
        "-lpthread"
        
    )

    target_link_libraries(Engine PRIVATE
        # ===== 1. Apple 系统框架 =====
        "-framework CoreVideo"
        "-framework CoreMedia"
        "-framework CoreFoundation"
        "-framework IOSurface"
        "-framework VideoToolbox"
        "-framework AudioToolbox"      # 你之前漏了这个
        "-framework CoreAudio"          # AudioToolbox 可能需要
        "-framework CoreGraphics"       # 有些图像处理需要

        # ===== 2. FFmpeg 库（从高层到底层） =====
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libavdevice.a
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libavfilter.a
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libavformat.a
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libavcodec.a
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libswresample.a
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libswscale.a
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/ffmpeg/libavutil.a

        # ===== 6. GLFW =====
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/glfw/libglfw3.a
        # ===== 7. FreeType2 ===== 暂时不用,现在文字只支持BMFont
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/freetype2/libfreetype.a
        # # ===== 8. shaderc =====
        # glsl 编译 spv 暂时不搁到项目中
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/mac/vulkan/lib/libshaderc_shared.1.dylib
    )
elseif(WIN32)
    
    target_link_libraries(Engine PRIVATE
        # glsl 编译 spv 暂时不搁到项目中
        # debug ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/vulkan/shaderc_sharedd.lib
        # optimized ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/vulkan/shaderc_shared.lib
        # freetype2 暂时不用,现在文字只支持BMFont
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/freetype2/freetype.lib
        # glfw3
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/glfw/lib-vc2022/glfw3.lib
        
        # ffmpeg
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/avdevice.lib
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/avfilter.lib
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/avformat.lib
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/avcodec.lib
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/swresample.lib
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/swscale.lib
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/windows/ffmpeg/lib/avutil.lib
    )
    get_property(EXE_DIR GLOBAL PROPERTY EXE_OUTPUT_DIR)
    
elseif(ANDROID)
    # 查找必要的 Android 库
    find_library(log-lib log)
    find_library(android-lib android)
    # 链接库
    target_link_libraries(Engine
        ${log-lib}
        ${android-lib}
        # ===== FreeType2 ===== 暂时不用,现在文字只支持BMFont
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/freetype2/${ANDROID_ABI}/libfreetype.a
        # shaderc
         # glsl 编译 spv 暂时不搁到项目中
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/vulkan/${ANDROID_ABI}/libshaderc.a
        # ffmpeg
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libavdevice.so
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libavfilter.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libavformat.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libavcodec.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libswresample.so
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libswscale.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/android/ffmpeg/${ANDROID_ABI}/libavutil.so
    )
elseif(OHOS OR DEFINED OHOS_PLATFORM)
    target_link_libraries(Engine
        libz.so
        libace_napi.z.so           # 提供 napi_module_register 等 NAPI 核心函数
        libace_ndk.z.so             # ✅ ArkUI/XComponent 原生接口库 (提供 OH_NativeXComponent_* API)
        libhilog_ndk.z.so          # 提供 HiLog 日志功能（如果需要）
        librawfile.z.so
        libnative_window.so
        libavplayer.so
        libnative_media_core.so
        libohaudio.so
        # shaderc
         # glsl 编译 spv 暂时不搁到项目中
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/harmony/vulkan/${OHOS_ARCH}/libshaderc_combined.a
        # ffmpeg
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/harmony/ffmpeg/${OHOS_ARCH}/libavformat.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/harmony/ffmpeg/${OHOS_ARCH}/libavcodec.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/harmony/ffmpeg/${OHOS_ARCH}/libswresample.so
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/harmony/ffmpeg/${OHOS_ARCH}/libswscale.so
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/harmony/ffmpeg/${OHOS_ARCH}/libavutil.so
    )
elseif(UNIX AND NOT APPLE)
    find_package(X11 REQUIRED)
    find_package(Threads REQUIRED)
    # 头文件包含
    target_include_directories(Engine PRIVATE
        ${X11_INCLUDE_DIR}
    )
    find_package(glfw3 REQUIRED)
    # 链接库
    target_link_libraries(Engine
        ${X11_LIBRARIES}
        Threads::Threads
        dl  # 动态链接库
        pthread
        # GLFW 静态库需要的额外 X11 扩展
        Xcursor
        Xinerama
        Xi
        Xrandr
        Xrender
        # shaderc
         # glsl 编译 spv 暂时不搁到项目中
        # ${CMAKE_CURRENT_SOURCE_DIR}/libs/linux/vulkan/libshaderc_shared.so.1
        # glfw3
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/linux/glfw/libglfw3.a
    )

else()
    message(FATAL_ERROR "Unsupported platform")
endif()

message(STATUS "Engine sources collected: ${ENGINE_CORE_SOURCES}")