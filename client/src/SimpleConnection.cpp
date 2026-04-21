/**
 * @file SimpleConnection.cpp
 * @brief Implementação das funções de conexão simples.
 */

#include "SimpleConnection.hpp"
#include "TcpUtils.hpp"
#include <iostream>
#include <string>
#include <sys/socket.h>


int startSimpleConnection(const std::string &host, int port) {
  int sockfd;
  std::string line;
  ssize_t bytes_sent;

  std::cout << "[Simple Client] Conectando em " << host << ":" << port
            << std::endl;

  sockfd = connectToServer(host, port);
  if (sockfd < 0) {
    return 1;
  }

  std::cout
      << "[Simple Client] Conectado! Digite mensagens (ou 'quit' para sair):"
      << std::endl;

  while (true) {
    std::cout << "> ";
    if (!std::getline(std::cin, line)) {
      break;
    }

    if (line == "quit" || line == "exit") {
      break;
    }

    line += "\n";

    bytes_sent = send(sockfd, line.c_str(), line.length(), 0);
    if (bytes_sent < 0) {
      std::cerr
          << "Erro ao enviar dados. O servidor pode ter fechado a conexão."
          << std::endl;
      break;
    }
  }

  closeConnection(sockfd);
  std::cout << "[Simple Client] Conexão encerrada." << std::endl;
  return 0;
}