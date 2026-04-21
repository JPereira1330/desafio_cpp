/**
 * @file TcpUtils.hpp
 * @brief Utilitários para gerenciamento de conexões TCP.
 */

#pragma once

#include <string>

/**
 * @brief Cria uma conexão TCP com o servidor especificado.
 *
 * @param host Endereço IP do servidor.
 * @param port Porta do servidor.
 * @return O file descriptor do socket ou -1 em caso de erro.
 */
int connectToServer(const std::string &host, int port);

/**
 * @brief Fecha a conexão de um socket de forma segura.
 *
 * @param sockfd File descriptor do socket a ser fechado.
 */
void closeConnection(int sockfd);
