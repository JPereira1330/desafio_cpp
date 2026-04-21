cmake_minimum_required(VERSION 3.20)
project(Desafio VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Coleta os arquivos fonte
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Encontra a biblioteca SSH
find_library(SSH_LIB ssh REQUIRED)

# Cria o executável principal
add_executable(Desafio ${SOURCES})
target_include_directories(Desafio PRIVATE src)
target_link_libraries(Desafio PRIVATE ${SSH_LIB})

# Copia o server.cfg para o diretório de build
configure_file(server.cfg ${CMAKE_CURRENT_BINARY_DIR}/server.cfg COPYONLY)
