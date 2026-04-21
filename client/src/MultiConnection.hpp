/**
 * @file MultiConnection.hpp
 * @brief Implementação de teste de estresse com múltiplas conexões simultâneas.
 */

#pragma once

#include <string>


/**
 * @brief Inicia o teste de estresse multi-conexão.
 * 
 * Abre múltiplas conexões em paralelo, enviando pacotes de dados aleatórios.
 * 
 * @param host Endereço IP do servidor.
 * @param port Porta do servidor.
 */
void startMultiConnection(const std::string &host, int port);
