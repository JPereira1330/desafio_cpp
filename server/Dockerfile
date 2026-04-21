# --- Estágio 1: Compilação ---
FROM ubuntu:24.04 AS builder

# Evita perguntas durante a instalação de pacotes
ENV DEBIAN_FRONTEND=noninteractive

# Instala ferramentas de build e a libssh
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libssh-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copia os arquivos do projeto
COPY . .

# Compila o projeto
RUN cmake -B build -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build

# --- Estágio 2: Execução ---
FROM ubuntu:24.04

# Instala apenas a biblioteca de execução do SSH
RUN apt-get update && apt-get install -y \
    libssh-4 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Cria a pasta de logs
RUN mkdir -p logs

# Copia o binário e arquivos necessários
COPY --from=builder /app/build/Desafio .
COPY --from=builder /app/server.cfg .
COPY --from=builder /app/server_rsa .

# Expõe a porta do servidor
EXPOSE 55432

# Comando de inicialização
CMD ["./Desafio"]
