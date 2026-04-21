/**
 * @file SimpleConnection.hpp
 * @brief Implementação de uma conexão TCP simples para envio de mensagens manuais.
 */

#pragma once

#include <string>


/**
 * @brief Inicia o loop de conexão simples.
 * 
 * Permite ao usuário digitar mensagens no console para serem enviadas ao servidor.
 * 
 * @param host Endereço IP do servidor.
 * @param port Porta do servidor.
 * @return 0 em caso de sucesso, 1 em caso de erro.
 */
int startSimpleConnection(const std::string &host, int port);