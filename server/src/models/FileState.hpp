/**
 * @file FileState.hpp
 * @brief Estrutura que mantém o estado da persistência de arquivos por cliente.
 */

#pragma once

#include <fstream>
#include <string>

/**
 * @namespace models
 * @brief Modelos de dados do sistema.
 */
namespace models {

/**
 * @struct FileState
 * @brief Representa o estado atual da escrita de logs de um cliente.
 */
struct FileState {
  std::ofstream stream;
  size_t currentSizeBytes = 0;
  std::string currentFileName;
  std::string baseTimestamp;
  int sequence = 1;
  std::string identifier;
};

}

