cmake_minimum_required(VERSION 3.10)
project(FlapCircle)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define o diretório dos includes
include_directories(${CMAKE_SOURCE_DIR}/libs/include)

# Define o diretório das bibliotecas
link_directories(${CMAKE_SOURCE_DIR}/libs)

# Adiciona o executável
add_executable(FlapCircle src/main.cpp)

# Linka as bibliotecas
target_link_libraries(FlapCircle glfw3 glew32 opengl32)
