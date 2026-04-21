/**
 * @file main.cpp
 * @brief Ponto de entrada do cliente de testes.
 */

#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>

#include "MultiConnection.hpp"
#include "SimpleConnection.hpp"
#include "SshConnection.hpp"

struct MenuOptions {
  int id;
  std::string description;
  std::function<void(const std::string &, int)> callback;
};

/**
 * @brief Função principal que exibe o menu e despacha as ações.
 *
 * @return EXIT_SUCCESS se finalizado normalmente.
 */
int main() {
  std::string host;
  int port;
  int choice = 0;

  std::cout << "IP do Servidor: ";
  std::cin >> host;
  std::cout << "Porta: ";
  std::cin >> port;

  std::vector<MenuOptions> menu = {
      {1, "Conecta, Habilita envio personalizado", startSimpleConnection},
      {2, "Conecta SSH", startSshConnection},
      {3, "Multiplas conexões e pacotes (Stress Test)", startMultiConnection},
      {9, "Sair", [](const std::string &, int) { std::exit(EXIT_SUCCESS); }},
  };

  std::cout << "\n====== [ MENU PRINCIPAL ] ======" << std::endl;
  for (const auto &menu_index : menu) {
    std::cout << " [ " << menu_index.id << " ] " << menu_index.description
              << std::endl;
  }

  std::cout << "============================\n";
  std::cout << "ESCOLHA UMA OPÇÃO: ";
  std::cin >> choice;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  for (const auto &menu_index : menu) {
    if (menu_index.id == choice) {
      menu_index.callback(host, port);
      return EXIT_SUCCESS;
    }
  }

  std::cout << "OPÇÃO INVALIDA!" << std::endl;
  return EXIT_FAILURE;
}
