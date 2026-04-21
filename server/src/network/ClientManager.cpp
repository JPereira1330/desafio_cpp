/**
 * @file ClientManager.cpp
 * @brief Implementação do gerenciamento de dados dos clientes.
 */

#include "ClientManager.hpp"
#include "core/FileManager.hpp"
#include <cerrno>
#include <cstring>
#include <iostream>
#include <sys/socket.h>
#include <vector>

namespace network {
namespace ClientManager {

ssize_t read(models::Client &client) {
  uint8_t buffer[4096];
  ssize_t bytesReceived = recv(client.getHandle(), buffer, sizeof(buffer), 0);

  if (bytesReceived > 0) {
    std::vector<uint8_t> data(buffer, buffer + bytesReceived);

    core::FileManager::write(client.getFileState(), data);

    std::cout << "[srv] Dados recebidos de " << client.getIdentification()
              << " (" << bytesReceived << " bytes)" << std::endl;
  } else if (bytesReceived == 0) {
    std::cout << "[srv] Cliente desconectado: " << client.getIdentification()
              << std::endl;
    core::FileManager::close(client.getFileState());
  } else {
    if (errno == EAGAIN || errno == EWOULDBLOCK) {
      std::cout << "[srv] Timeout atingido para " << client.getIdentification()
                << ". Fechando conexão por inatividade." << std::endl;
    } else {
      std::cerr << "[srv] Erro na leitura de " << client.getIdentification()
                << ": " << strerror(errno) << std::endl;
    }
    core::FileManager::close(client.getFileState());
  }

  return bytesReceived;
}

} // namespace ClientManager
} // namespace network
