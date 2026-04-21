/**
 * @file SshAdmin.hpp
 * @brief Gerenciador da interface administrativa via SSH.
 */

#pragma once

#include "models/Client.hpp"
#include <libssh/libssh.h>
#include <libssh/server.h>
#include <memory>
#include <string>

namespace network {

/**
 * @namespace SshAdmin
 * @brief Funções para gerenciar o acesso administrativo seguro.
 */
namespace SshAdmin {

/**
 * @brief Assume o controle da conexão TCP e inicia a sessão SSH.
 *
 * Realiza o handshake, autenticação e despacha para o shell interativo.
 *
 * @param client unique_ptr para o objeto Client que originou a conexão.
 */
void handle(std::unique_ptr<models::Client> client);

} // namespace SshAdmin
} // namespace network
