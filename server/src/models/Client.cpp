/**
 * @file Client.cpp
 * @brief Implementação dos métodos da classe Client.
 */

#include "Client.hpp"
#include <iostream>
#include <unistd.h>

namespace models {

Client::~Client() {
  if (handle >= 0) {
    close(handle);
    handle = -1;
  }
}

int32_t Client::getHandle() const { return handle; }

void Client::releaseHandle() { handle = -1; }

std::string Client::getIdentification() const { return identification; }

FileState &Client::getFileState() { return fileState; }

} // namespace models