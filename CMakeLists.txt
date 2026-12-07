cmake_minimum_required(VERSION 3.16)
project(HorrorWorld C CXX)
set(CMAKE_CXX_STANDARD 17)

# Build GLFW from source
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(external/glfw)

# FreeType from source, optional features off so it doesn't look for other libraries
set(FT_DISABLE_ZLIB     ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2    ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG      ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI   ON CACHE BOOL "" FORCE)
add_subdirectory(external/freetype)

# Assimp (loads .obj/.fbx models)
if (WIN32)
    # Windows: the prebuilt lib + dll from the Model Loading lab (MSVC x64).
    # external/assimp/include  -> headers
    # external/assimp/lib      -> assimp-vc143-mt.lib
    # external/assimp/bin      -> assimp-vc143-mt.dll (copied next to the .exe after each build)
    add_library(assimp SHARED IMPORTED)
    set_target_properties(assimp PROPERTIES
        IMPORTED_IMPLIB   "${CMAKE_SOURCE_DIR}/external/assimp/lib/assimp-vc143-mt.lib"
        IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/external/assimp/bin/assimp-vc143-mt.dll"
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/external/assimp/include"
    )
    set(ASSIMP_TARGET assimp)
else()
    # Mac (and Linux): install once with   brew install assimp
    # /opt/homebrew = Apple Silicon Macs, /usr/local = Intel Macs
    list(APPEND CMAKE_PREFIX_PATH /opt/homebrew /usr/local)
    find_package(assimp CONFIG REQUIRED)
    set(ASSIMP_TARGET assimp::assimp)
endif()

# Every .cpp in src/ is included automatically
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(HorrorWorld ${SOURCES} external/glad/src/glad.c)

target_include_directories(HorrorWorld PRIVATE
    external
    external/glad/include
    external/glm
    external/stb
    external/miniaudio
    src/core src/model src/world src/player src/camera
    src/interaction src/lighting src/horror src/ui src/audio src/game
)

find_package(OpenGL REQUIRED)
target_link_libraries(HorrorWorld PRIVATE glfw OpenGL::GL freetype ${ASSIMP_TARGET})

# Lets code find assets and shaders from anywhere
target_compile_definitions(HorrorWorld PRIVATE
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
    SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/"
)

# Windows: the assimp .dll must sit next to the .exe
if (WIN32)
    add_custom_command(TARGET HorrorWorld POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/external/assimp/bin/assimp-vc143-mt.dll"
            "$<TARGET_FILE_DIR:HorrorWorld>"
    )
endif()

if (APPLE)
    target_compile_definitions(HorrorWorld PRIVATE GL_SILENCE_DEPRECATION)
    target_link_libraries(HorrorWorld PRIVATE "-framework CoreFoundation" "-framework CoreAudio" "-framework AudioToolbox")
endif()
