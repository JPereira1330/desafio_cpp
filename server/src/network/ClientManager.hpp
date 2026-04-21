/**
 * @file ClientManager.hpp
 * @brief Gerenciador de leitura e processamento de dados dos clientes
 * conectados.
 */

#pragma once

#include "models/Client.hpp"
#include <string>
#include <sys/types.h>

/**
 * @namespace network::ClientManager
 * @brief Funções para gerenciar o tráfego de dados dos clientes.
 */
namespace network {
namespace ClientManager {

/**
 * @brief Lê dados do socket do cliente e delega para o FileManager salvar.
 *
 * @param client Referência para o objeto cliente.
 * @return Número de bytes lidos, 0 para desconexão ou -1 para erro.
 */
ssize_t read(models::Client &client);

} // namespace ClientManager
} // namespace network
