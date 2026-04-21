/**
 * @file Client.hpp
 * @brief Representação de um cliente conectado ao servidor.
 */

#pragma once

#include "FileState.hpp"
#include <cstdint>
#include <string>

namespace models {

/**
 * @class Client
 * @brief Classe que encapsula o socket e as informações de estado de um cliente.
 */
class Client {
public:
  /**
   * @brief Construtor do cliente.
   * @param handle O descritor do socket.
   * @param identification String de identificação (IP:Porta).
   */
  Client(int32_t handle, std::string identification)
      : handle(handle), identification(std::move(identification)) {
    fileState.identifier = this->identification;
  }

  /**
   * @brief Destrutor. Garante o fechamento do socket.
   */
  ~Client();

  Client(const Client &) = delete;
  Client &operator=(const Client &) = delete;

  Client(Client &&) noexcept = default;
  Client &operator=(Client &&) noexcept = default;

  int32_t getHandle() const;
  void releaseHandle();
  std::string getIdentification() const;
  FileState &getFileState();

private:
  int32_t handle;
  std::string identification;
  FileState fileState;
};

} // namespace models