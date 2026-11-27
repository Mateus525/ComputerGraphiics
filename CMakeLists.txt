cmake_minimum_required(VERSION 3.24)
project(OpenGLApp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# --- Dependencies ---------------------------------------------------------
include(FetchContent)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON  CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.16
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(SDL3)

add_subdirectory(external/glad)

find_package(OpenGL REQUIRED)

# --- Application ----------------------------------------------------------
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/stb_image.cpp
    src/Utils.h src/Utils.cpp
    src/Background.h src/Background.cpp
    src/SpriteTexture.h src/SpriteTexture.cpp
    src/SpriteRenderer.h src/SpriteRenderer.cpp
    src/SpriteSheet.h src/SpriteSheet.cpp
    src/Animation.h
    src/Transform.h
)

target_include_directories(${PROJECT_NAME} PRIVATE external)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 glad OpenGL::GL opengl32)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# --- Assets ---------------------------------------------------------------
# Copy the assets next to the executable after every build.
# (If you create the graphics folder later, run "cmake --preset default" again.)
if (EXISTS ${CMAKE_SOURCE_DIR}/assets)
  add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
	    $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets)
endif()

# --- IDE settings ---------------------------------------------------------
# Run from the executable's folder inside the IDEs, so "graphics/..." is found
set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY  "${CMAKE_SOURCE_DIR}"
    XCODE_SCHEME_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
set_target_properties(glad PROPERTIES FOLDER "external")
if(TARGET SDL3-static)
    set_target_properties(SDL3-static PROPERTIES FOLDER "external")
endif()

