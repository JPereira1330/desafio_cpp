/**
 * @file Server.cpp
 * @brief Implementação dos métodos da classe Server.
 */

#include "Server.hpp"
#include "core/Config.hpp"
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

namespace network {

Server::Server() : serverSocket(-1) {
  port = core::Config::getInstance().getPort();
}

Server::~Server() { stop(); }

void Server::start() {
  sockaddr_in serverAddr{};

  serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocket == -1) {
    throw std::runtime_error("Falha ao criar socket do servidor");
  }

  int opt = 1;
  setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  serverAddr.sin_family = AF_INET;
  serverAddr.sin_addr.s_addr = INADDR_ANY;
  serverAddr.sin_port = htons(port);

  if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) <
      0) {
    throw std::runtime_error("Falha no bind na porta " + std::to_string(port));
  }

  if (listen(serverSocket, 10) < 0) {
    throw std::runtime_error("Falha ao iniciar listen");
  }

  std::cout << "[srv] Servidor rodando na porta " << port << std::endl;
}

std::unique_ptr<models::Client> Server::acceptClient() {
  sockaddr_in clientAddr{};
  socklen_t clientLen = sizeof(clientAddr);

  int clientSocket =
      accept(serverSocket, (struct sockaddr *)&clientAddr, &clientLen);

  if (clientSocket < 0) {
    return nullptr;
  }

  char ipStr[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &clientAddr.sin_addr, ipStr, INET_ADDRSTRLEN);

  std::string identification =
      std::string(ipStr) + ":" + std::to_string(ntohs(clientAddr.sin_port));

  std::cout << "[srv] Nova conexão aceita: " << identification << std::endl;

  struct timeval tv;
  tv.tv_sec =
      static_cast<time_t>(core::Config::getInstance().getClientTimeout());
  tv.tv_usec = 0;
  if (setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
    std::cerr << "[srv] Alerta: Não foi possível configurar timeout para "
              << identification << std::endl;
  }

  return std::make_unique<models::Client>(clientSocket, identification);
}

void Server::stop() {
  if (serverSocket != -1) {
    close(serverSocket);
    serverSocket = -1;
    std::cout << "[srv] Servidor parado." << std::endl;
  }
}

} // namespace network
