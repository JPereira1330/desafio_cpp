/**
 * @file TcpUtils.cpp
 * @brief Implementação dos utilitários de rede TCP.
 */

#include "TcpUtils.hpp"
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

int connectToServer(const std::string &host, int port) {
  int sockfd;
  struct sockaddr_in serv_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    std::cerr << "Erro ao criar socket." << std::endl;
    return -1;
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(port);

  if (inet_pton(AF_INET, host.c_str(), &serv_addr.sin_addr) <= 0) {
    std::cerr << "Endereço inválido ou não suportado: " << host << std::endl;
    close(sockfd);
    return -1;
  }

  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    std::cerr << "Falha na conexão com " << host << ":" << port << std::endl;
    close(sockfd);
    return -1;
  }

  return sockfd;
}

void closeConnection(int sockfd) {
  if (sockfd >= 0) {
    close(sockfd);
  }
}
