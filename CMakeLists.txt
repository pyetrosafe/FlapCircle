cmake_minimum_required(VERSION 3.10)
project(FlapCircle)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define o diretório dos includes
include_directories(${CMAKE_SOURCE_DIR}/libs/include)

# Define o diretório das bibliotecas
link_directories(${CMAKE_SOURCE_DIR}/libs)

# Adiciona o executável
add_executable(FlapCircle src/main.cpp src/Shader.cpp src/Player.cpp src/Game.cpp src/PipeManager.cpp src/Renderer.cpp)

# Linka as bibliotecas
target_link_libraries(FlapCircle glfw3 glew32 opengl32)

# Copia a pasta shaders para o diretório de build
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
