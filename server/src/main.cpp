/**
 * @file main.cpp
 * @brief Ponto de entrada do servidor. Gerencia threads e sinais de
 * encerramento.
 */

#include "core/Config.hpp"
#include "network/ClientManager.hpp"
#include "network/Server.hpp"
#include "network/SshAdmin.hpp"
#include <atomic>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <sys/socket.h>
#include <thread>

std::atomic<bool> keepRunning(true);

/**
 * @brief Tratador de sinais para encerramento gracioso.
 * @param signum Número do sinal recebido.
 */
void signalHandler(int signum) {
  std::cout << "\n[Main] Sinal (" << signum << ") recebido. Encerrando..."
            << std::endl;
  keepRunning = false;
}

/**
 * @brief Função que será executada em uma thread separada para cada cliente.
 * @param client unique_ptr contendo o objeto do cliente.
 */
void handleClientSession(std::unique_ptr<models::Client> client) {
  char peek_buf[4];

  const std::string id = client->getIdentification();
  std::cout << "[Thread] Iniciada sessão para: " << id << std::endl;

  ssize_t peek_bytes = recv(client->getHandle(), peek_buf, 4, MSG_PEEK);

  if (peek_bytes >= 4 && std::strncmp(peek_buf, "SSH-", 4) == 0) {
    network::SshAdmin::handle(std::move(client));
  } else {
    while (true) {
      ssize_t bytes = network::ClientManager::read(*client);
      if (bytes <= 0)
        break;
    }
  }

  std::cout << "[Thread] Finalizada sessão para: " << id << std::endl;
}

int main() {
  struct sigaction sa;
  sa.sa_handler = signalHandler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;

  if (sigaction(SIGINT, &sa, NULL) == -1)
    std::cerr << "Erro ao configurar SIGINT" << std::endl;
  if (sigaction(SIGTERM, &sa, NULL) == -1)
    std::cerr << "Erro ao configurar SIGTERM" << std::endl;

  std::signal(SIGPIPE, SIG_IGN);

  try {
    network::Server server;
    server.start();

    std::cout << "[srv] Servidor pronto. Limite de conexões simultâneas: "
              << core::Config::getInstance().getMaxConnections() << std::endl;

    while (keepRunning) {
      auto client = server.acceptClient();
      if (!client) {
        if (!keepRunning)
          break;
        continue;
      }
      std::thread t(handleClientSession, std::move(client));
      t.detach();
    }

    server.stop();
  } catch (const std::exception &e) {
    std::cerr << "[srv] Erro fatal: " << e.what() << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}