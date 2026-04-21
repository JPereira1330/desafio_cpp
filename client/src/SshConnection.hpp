/**
 * @file SshConnection.hpp
 * @brief Cliente de shell interativo via SSH.
 */

#pragma once

#include <string>

/**
 * @brief Inicia uma conexão SSH interativa.
 *
 * Estabelece uma sessão SSH, autentica o usuário e abre uma shell remota.
 *
 * @param host Endereço IP do servidor.
 * @param port Porta do servidor.
 * @return EXIT_SUCCESS em caso de sucesso, EXIT_FAILURE em caso de erro.
 */
int startSshConnection(const std::string &host, int port);