# Desafio C++

Um projeto de cliente-servidor para gerenciamento remoto de arquivos via SSH e TCP em C++.

## 📋 Arquitetura

```
┌─────────────────────────────────────────────────────────┐
│                      CLIENT                              │
├─────────────────────────────────────────────────────────┤
│  • MultiConnection.cpp/hpp  - Conexões múltiplas        │
│  • SimpleConnection.cpp/hpp - Conexão simples           │
│  • SshConnection.cpp/hpp    - Conexão SSH              │
│  • TcpUtils.cpp/hpp         - Utilitários TCP          │
└─────────────────────────────────────────────────────────┘
                            ↕
              SSH/TCP Communication
                            ↕
┌─────────────────────────────────────────────────────────┐
│                      SERVER                              │
├─────────────────────────────────────────────────────────┤
│  Core/                                                   │
│  ├── Config.cpp/hpp      - Gerenciamento de config      │
│  ├── FileManager.cpp/hpp - Gerenciamento de arquivos    │
│  └── SSHFunc.cpp/hpp     - Funções SSH                  │
│                                                          │
│  Models/                                                 │
│  ├── Client.cpp/hpp      - Modelo de cliente            │
│  └── FileState.hpp       - Estado de arquivos           │
│                                                          │
│  Network/                                                │
│  ├── Server.cpp/hpp      - Servidor principal           │
│  ├── ClientManager.cpp/hpp - Gerenciador de clientes    │
│  └── SshAdmin.cpp/hpp    - Administração SSH            │
└─────────────────────────────────────────────────────────┘
```

## 🔧 Requisitos

- C++11 ou superior
- CMake 3.10+
- OpenSSL (para SSL/TLS)
- libssh (para SSH)
- Make (para client)

## 📦 Compilação

### Client

```bash
cd client
make
```

O binário será gerado como `client_test`.

### Server

```bash
cd server
mkdir -p build
cd build
cmake ..
cmake --build .
```

O binário será gerado em `build/src/`.

## 🚀 Execução

### Server

```bash
cd server/build
./src/main
```

### Client

```bash
cd client
./client_test [opções]
```

## 📄 Estrutura de Configuração

O servidor utiliza um arquivo de configuração `server.cfg` com as definições de:
- Porta de escuta
- Certificados SSH
- Caminhos de armazenamento de arquivos

## 🔐 Segurança

- Autenticação SSH com chaves (server_rsa)
- Comunicação criptografada via SSL/TLS
- Gerenciamento de múltiplos clientes simultâneos