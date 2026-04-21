/**
 * @file MultiConnection.cpp
 * @brief Implementação do teste de estresse multi-conexão.
 */

#include "MultiConnection.hpp"
#include "TcpUtils.hpp"
#include <iostream>
#include <random>
#include <sys/socket.h>
#include <thread>
#include <vector>


/**
 * @brief Thread de trabalho que envia dados aleatórios.
 *
 * @param host Endereço IP do servidor.
 * @param port Porta do servidor.
 */
void workerThread(const std::string &host, int port) {
  int sockfd;
  ssize_t bytes_sent;

  sockfd = connectToServer(host, port);
  if (sockfd < 0) {
    return;
  }

  // Gera 4096 bytes de dados aleatórios
  std::vector<char> buffer(4096);
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dis(0, 255);

  for (size_t i = 0; i < buffer.size(); ++i) {
    buffer[i] = static_cast<char>(dis(gen));
  }

  // Envia os dados
  bytes_sent = send(sockfd, buffer.data(), buffer.size(), 0);
  if (bytes_sent < 0) {
    std::cerr << "Erro ao enviar dados." << std::endl;
  }

  // Fecha a conexão
  closeConnection(sockfd);
}

void startMultiConnection(const std::string &host, int port) {
  int num_connections = 0;
  std::vector<std::thread> threads;

  std::cout << "Quantas conexões simultâneas deseja abrir? ";
  std::cin >> num_connections;

  if (num_connections <= 0) {
    std::cout << "Número inválido." << std::endl;
    return;
  }

  std::cout << "[Multi Client] Iniciando " << num_connections
            << " conexões para enviar 4096 bytes de dados aleatórios..."
            << std::endl;

  for (int i = 0; i < num_connections; ++i) {
    threads.emplace_back(workerThread, host, port);
  }

  for (auto &t : threads) {
    if (t.joinable()) {
      t.join();
    }
  }

  std::cout << "[Multi Client] Teste concluído." << std::endl;
}
