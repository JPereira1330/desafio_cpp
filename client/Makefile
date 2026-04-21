# Variáveis do Compilador
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I./src
LDFLAGS = -lssh

# Nome do Executável
TARGET = client_test

# Localização dos arquivos
SRC_DIR = src
BUILD_DIR = build

# Coleta os .cpp e gera os caminhos para os .o dentro de build/
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

# Regra principal
all: $(BUILD_DIR) $(TARGET)

# Cria o diretório de build se não existir
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Linkagem final
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Regra para arquivos objeto (dentro da pasta build)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpeza
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean
