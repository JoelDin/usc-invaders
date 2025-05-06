cmake_minimum_required(VERSION 3.10)
project(USC_Invaders LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Prefer the GLVND OpenGL libraries on Linux
set(OpenGL_GL_PREFERENCE "GLVND")
find_package(OpenGL REQUIRED)

find_package(glfw3 3.3 REQUIRED)
find_package(glm REQUIRED)

# ----------------------------------------------------------------------------
# GLAD (OpenGL 3.3 core loader), bundled in external/glad
# ----------------------------------------------------------------------------
add_library(glad STATIC external/glad/glad.c)
target_include_directories(glad PUBLIC external/glad)
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})

# ----------------------------------------------------------------------------
# Game executable
# ----------------------------------------------------------------------------
add_executable(usc_invaders src/main.cpp)
target_include_directories(usc_invaders PRIVATE src external)
if(TARGET glm::glm)
    set(GLM_TARGET glm::glm)
else()
    set(GLM_TARGET glm)
endif()
target_link_libraries(usc_invaders PRIVATE glad glfw ${GLM_TARGET} OpenGL::GL)

# Copy shaders and assets next to the executable so the game can be launched
# from any working directory (paths are resolved relative to the binary).
add_custom_command(TARGET usc_invaders POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:usc_invaders>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets  $<TARGET_FILE_DIR:usc_invaders>/assets
    COMMENT "Copying shaders and assets next to the executable")
