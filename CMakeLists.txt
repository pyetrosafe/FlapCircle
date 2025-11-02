cmake_minimum_required(VERSION 3.10)
project(FlapCircle)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define o diretório dos includes
include_directories(${CMAKE_SOURCE_DIR}/libs/include)

# Define o diretório das bibliotecas
link_directories(
    ${CMAKE_SOURCE_DIR}/libs/lib
    ${CMAKE_SOURCE_DIR}/libs/lib/Release/x64
)

# Adiciona o executável
add_executable(FlapCircle src/main.cpp src/Shader.cpp src/Player.cpp src/Game.cpp src/PipeManager.cpp src/Renderer.cpp src/Texture.cpp)

# Linka as bibliotecas
target_link_libraries(FlapCircle glfw3 glew32 opengl32 freetype)

add_custom_command(TARGET FlapCircle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/shaders" "${CMAKE_BINARY_DIR}/shaders"
)

add_custom_command(TARGET FlapCircle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/fonts" "${CMAKE_BINARY_DIR}/fonts"
)

add_custom_command(TARGET FlapCircle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/sprites" "${CMAKE_BINARY_DIR}/sprites"
)

add_custom_command(TARGET FlapCircle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/libs/bin" "${CMAKE_BINARY_DIR}"
)
