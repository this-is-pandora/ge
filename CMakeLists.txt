cmake_minimum_required(VERSION 3.20)
project(ge LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# If SDL3 isn't found, configure with -DCMAKE_PREFIX_PATH=/external/SDL3
#find_package(SDL3 REQUIRED CONFIG)
add_subdirectory(external/SDL3 EXCLUDE_FROM_ALL)
find_package(OpenGL REQUIRED)
#add_subdirectory(external/JoltPhysics/build EXCLUDE_FROM_ALL)
#find_package(JoltPhysics REQUIRED)
# Change this if your ImGui folder is somewhere else.
set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/external/imgui" CACHE PATH "Dear ImGui source folder")

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui SYSTEM PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3 OpenGL::GL ${CMAKE_DL_LIBS})

include(FetchContent)
set(USE_STATIC_MSVC_RUNTIME_LIBRARY OFF CACHE BOOL "" FORCE)

# jolt physics
FetchContent_Declare(JoltPhysics
    GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
    GIT_TAG v5.7.0
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR Build)
FetchContent_MakeAvailable(JoltPhysics)

# doctest for test
add_library(core INTERFACE)
target_include_directories(core INTERFACE ${CMAKE_SOURCE_DIR}/src)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(test)
endif()

add_executable(ge src/main.cpp)
target_include_directories(ge PRIVATE ${JoltPhysics_SOURCE_DIR}/..)
target_link_libraries(ge PRIVATE core)
target_link_libraries(ge PRIVATE imgui)
#target_link_libraries((ge PRIVATE Jolt))
if(MSVC)
    target_compile_options(ge PRIVATE /W4)
else()
    target_compile_options(ge PRIVATE -Wall -Wextra)
endif()

# On Windows, put SDL3.dll next to the .exe.
if(WIN32)
    add_custom_command(TARGET ge POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:ge>)
endif()