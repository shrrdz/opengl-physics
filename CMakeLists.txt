cmake_minimum_required(VERSION 3.20)

project(ogl-physics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

set(CMAKE_COLOR_DIAGNOSTICS ON)

set(DIR_LIB ${CMAKE_SOURCE_DIR}/lib)
set(DIR_INCLUDE ${CMAKE_SOURCE_DIR}/lib/include)

# collect the source files
file(GLOB_RECURSE SRC_FILES src/*.cpp lib/include/imgui/*.cpp)

add_executable(${PROJECT_NAME} ${SRC_FILES})

# ┌----------------------------------------------------┐
# |  compiler flags                                    |
# └----------------------------------------------------┘

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -O2 -march=native)

# ┌----------------------------------------------------┐
# |  linker flags                                      |
# └----------------------------------------------------┘

target_link_options(${PROJECT_NAME} PRIVATE -flto -static -static-libgcc -static-libstdc++)

# ┌----------------------------------------------------┐
# |  target properties                                 |
# └----------------------------------------------------┘

set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/out)

# ┌----------------------------------------------------┐
# |  compile definitions                               |
# └----------------------------------------------------┘

# GLEW is static, therefore a define is required
target_compile_definitions(${PROJECT_NAME} PRIVATE GLEW_STATIC)

# ┌----------------------------------------------------┐
# |  include directories                               |
# └----------------------------------------------------┘

target_include_directories(${PROJECT_NAME} PRIVATE ${DIR_INCLUDE})

# ┌----------------------------------------------------┐
# |  library directories                               |
# └----------------------------------------------------┘

target_link_directories(${PROJECT_NAME} PRIVATE ${DIR_LIB})

# link the libraries
target_link_libraries(${PROJECT_NAME} PRIVATE glew32 glfw3 opengl32 stdc++exp)
