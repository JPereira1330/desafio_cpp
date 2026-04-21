# Cliente de Testes - Desafio

Este é o cliente de testes para o servidor TCP/SSH do projeto Desafio. Ele oferece diferentes modos de interação para validar as funcionalidades do servidor, incluindo envio de dados simples, shell SSH e testes de estresse.

## Requisitos

Para compilar e executar o cliente, você precisará de:

-   **Compilador C++**: Suporte a C++17 (ex: `g++` 7.0+)
-   **Biblioteca libssh**: Necessária para a funcionalidade de SSH.
    -   No Ubuntu/Debian: `sudo apt-get install libssh-dev`
    -   No Fedora: `sudo dnf install libssh-devel`
-   **Make**: Para gerenciar o processo de compilação.

## Compilação

Para compilar o cliente, execute o seguinte comando na raiz do diretório `client`:

```bash
make
```

Isso gerará o executável `client_test`. Para limpar os arquivos compilados:

```bash
make clean
```

## Como Usar

Execute o binário gerado:

```bash
./client_test
```

Ao iniciar, o programa solicitará o **IP do Servidor** e a **Porta**. Em seguida, um menu principal será exibido:

1.  **Conecta, Habilita envio personalizado**: Abre uma conexão TCP e permite enviar strings manualmente linha a linha.
2.  **Conecta SSH**: Inicia uma sessão SSH interativa. Use o usuário `admin` e senha `admin` (configuração padrão).
3.  **Multiplas conexões e pacotes (Stress Test)**: Solicita um número X de conexões. O cliente abrirá todas simultaneamente e enviará 4096 bytes de dados aleatórios em cada uma.
9.  **Sair**: Encerra o programa.

## Estrutura do Código

-   `main.cpp`: Ponto de entrada e lógica do menu principal.
*   `TcpUtils.cpp/hpp`: Utilitários de baixo nível para criação e fechamento de sockets.
-   `SimpleConnection.cpp/hpp`: Lógica para o envio manual de dados TCP.
-   `SshConnection.cpp/hpp`: Implementação do cliente SSH.
-   `MultiConnection.cpp/hpp`: Lógica para disparar múltiplas threads de conexão.

## Documentação

O código está documentado no formato **Doxygen**. Para gerar a documentação em HTML (caso tenha o Doxygen instalado):

```bash
doxygen -g # Gera o arquivo de configuração Doxyfile
doxygen Doxyfile
```
