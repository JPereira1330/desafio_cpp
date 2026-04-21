/**
 * @file FileManager.hpp
 * @brief Serviço responsável pela persistência de dados em arquivos com suporte
 * a rotação.
 */

#pragma once

#include "models/FileState.hpp"
#include <cstdint>
#include <vector>

/**
 * @namespace FileManager
 * @brief Espaço de nomes para funções de gerenciamento de arquivos.
 */
namespace core::FileManager {

/**
 * @brief Salva dados binários em arquivos, gerenciando a rotação se necessário.
 *
 * @param state O estado do arquivo (único por conexão).
 * @param data Os dados a serem salvos.
 */
void write(models::FileState &state, const std::vector<uint8_t> &data);

/**
 * @brief Fecha o stream de arquivo associado ao estado.
 *
 * @param state O estado do arquivo a ser fechado.
 */
void close(models::FileState &state);

} // namespace core::FileManager
