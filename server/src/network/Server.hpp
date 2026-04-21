/**
 * @file Server.hpp
 * @brief Classe responsável por gerenciar o socket do servidor e aceitar novas conexões.
 */

#pragma once

#include "models/Client.hpp"
#include <cstdint>
#include <memory>

namespace network {

/**
 * @class Server
 * @brief Encapsula a lógica de socket do servidor (bind, listen, accept).
 */
class Server {
public:
  Server();
  ~Server();

  /**
   * @brief Inicializa o servidor.
   *
   * Cria o socket, vincula à porta e inicia a escuta.
   */
  void start();

  /**
   * @brief Bloqueia até aceitar uma nova conexão.
   * @return unique_ptr para o novo Client conectado.
   */
  std::unique_ptr<models::Client> acceptClient();

  /**
   * @brief Encerra o servidor e fecha o socket principal.
   */
  void stop();

private:
  int serverSocket;
  uint16_t port;
};

} // namespace network
