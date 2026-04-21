/**
 * @file SSHFunc.hpp
 * @brief Funções auxiliares para manipulação de sessões e canais SSH.
 */

#pragma once

#include "models/FileState.hpp"
#include <libssh/libssh.h>
#include <libssh/server.h>
#include <string>

/**
 * @namespace SSHFunc
 * @brief Funções para autenticação, abertura de canal e processamento de shell
 * SSH.
 */
namespace core {
namespace SSHFunc {

/**
 * @brief Realiza a autenticação de usuário e senha.
 */
bool authenticate(ssh_session session);

/**
 * @brief Aceita a abertura de um canal de sessão.
 */
ssh_channel openChannel(ssh_session session);

/**
 * @brief Processa requisições de PTY e Shell.
 */
bool ptyRequest(ssh_session session);

/**
 * @brief Interpreta e executa comandos recebidos via shell SSH.
 */
void processCommand(ssh_channel channel, const std::string &cmd,
                    bool &keepRunning);

/**
 * @brief Loop principal do shell interativo.
 */
void shell(ssh_channel channel, models::FileState &fileState);

} // namespace SSHFunc
} // namespace core