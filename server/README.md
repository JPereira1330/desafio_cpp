# Servidor TCP/SSH - Desafio

Servidor de captura e persistência de dados TCP com rotação automática de arquivos de log e interface administrativa via SSH.

## Requisitos

### Compilação Local

-   **Compilador C++**: Suporte a C++17 (ex: `g++` 7.0+)
-   **CMake**: 3.16+
-   **Biblioteca libssh**: Necessária para a funcionalidade de SSH Admin.
    -   Ubuntu/Debian: `sudo apt-get install build-essential cmake libssh-dev`
    -   Fedora: `sudo dnf install gcc-c++ cmake libssh-devel`

### Execução via Docker

-   **Docker** ou **Podman** instalado.

## Compilação Local

```bash
cd server
cmake --preset debug
cmake --build --preset debug
```

O binário será gerado em `build/debug/Desafio`.

## Execução Local

```bash
cd server
./build/debug/Desafio
```

O servidor lê as configurações do arquivo `server.cfg` no diretório de execução.

## Executando com Docker

### 1. Construir a imagem

```bash
cd server
docker build -t desafio-server .
```

### 2. Executar o container

O volume `-v` mapeia a pasta `logs/` do container para a pasta `logs/` local, garantindo que os arquivos de log gerados dentro do container sejam persistidos no host:

```bash
docker run -d \
  -p 55432:55432 \
  -v $(pwd)/logs:/app/logs \
  --name desafio-server \
  desafio-server
```

> **Podman no Fedora/Bazzite (SELinux):** Use a flag `:Z` no volume para conceder ao container permissão de escrita na pasta do host:
> ```bash
> podman run -d \
>   -p 55432:55432 \
>   -v $(pwd)/logs:/app/logs:Z \
>   --name desafio-server \
>   desafio-server
> ```

### 3. Verificar os logs em tempo real

Como os logs são mapeados para fora do container, basta acompanhar pelo host:

```bash
tail -f logs/*.log
```

### 4. Parar o servidor

O servidor está preparado para receber sinais de encerramento (`SIGTERM`) e fechar os arquivos corretamente:

```bash
docker stop desafio-server
```

### 5. Remover o container

```bash
docker rm desafio-server
```

## Configuração (`server.cfg`)

| Chave             | Descrição                                      | Padrão       |
| ----------------- | ---------------------------------------------- | ------------ |
| `PORT`            | Porta TCP de escuta                            | `55432`      |
| `FILE_PREFIX`     | Prefixo nos nomes dos arquivos de log          | `C_`         |
| `FILE_MAX_BYTES`  | Tamanho máximo (bytes) de cada arquivo de log  | `1024`       |
| `CLIENT_TIMEOUT`  | Timeout de inatividade do cliente (segundos)   | `30`         |
| `MAX_CONNECTIONS` | Número máximo de conexões simultâneas          | `100`        |
| `SSH_KEY_PATH`    | Caminho para a chave RSA do servidor SSH       | `server_rsa` |

## Estrutura do Código

```
server/src/
├── core/                    # Namespace: core
│   ├── Config.cpp/hpp       # Singleton de configuração
│   ├── FileManager.cpp/hpp  # Persistência com rotação de arquivos
│   └── SSHFunc.cpp/hpp      # Funções auxiliares do protocolo SSH
├── models/                  # Namespace: models
│   ├── Client.cpp/hpp       # Representação de um cliente conectado
│   └── FileState.hpp        # Estado de escrita de logs por cliente
├── network/                 # Namespace: network
│   ├── ClientManager.cpp/hpp # Leitura de dados TCP
│   ├── Server.cpp/hpp       # Socket do servidor (bind, listen, accept)
│   └── SshAdmin.cpp/hpp     # Orquestrador da sessão SSH admin
└── main.cpp                 # Ponto de entrada e watchdog de threads
```

## Status dos Requisitos

### Básicas
- [x] Porta configurável via arquivo de configuração
- [x] Tamanho dos arquivos salvos configurável
- [x] Comunicação TCP
- [x] Todos os dados transmitidos armazenados corretamente
- [x] Arquivos nunca excedem o tamanho máximo configurado

### Intermediárias
- [x] Arquivo anterior com exatamente o tamanho máximo configurado
- [x] Nome do arquivo configurável (prefixo + timestamp)
- [x] Timer de inatividade configurável com desconexão automática

### Avançadas
- [x] Conexão simultânea de vários clientes
- [x] Dados de cada conexão em arquivos separados com sequência própria
- [x] Interface administrativa via SSH para alterar configurações em tempo real

