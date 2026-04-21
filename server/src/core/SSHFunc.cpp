/**
 * @file SSHFunc.cpp
 * @brief Implementação das funções de suporte SSH.
 */

#include "SSHFunc.hpp"
#include "core/Config.hpp"
#include "core/FileManager.hpp"
#include <libssh/libssh.h>
#include <libssh/server.h>
#include <sstream>
#include <string>
#include <vector>

namespace core {
namespace SSHFunc {

bool authenticate(ssh_session session) {
  ssh_message message;
  std::string user, pass;
  bool authenticated = false;

  while (!authenticated && (message = ssh_message_get(session)) != nullptr) {
    if (ssh_message_type(message) != SSH_REQUEST_AUTH) {
      ssh_message_reply_default(message);
      ssh_message_free(message);
      continue;
    }

    if (ssh_message_subtype(message) != SSH_AUTH_METHOD_PASSWORD) {
      ssh_message_auth_set_methods(message, SSH_AUTH_METHOD_PASSWORD);
      ssh_message_reply_default(message);
      ssh_message_free(message);
      continue;
    }

    user = std::string(ssh_message_auth_user(message));
    pass = std::string(ssh_message_auth_password(message));

    if (user == "admin" && pass == "admin") {
      authenticated = true;
      ssh_message_auth_reply_success(message, 0);
    } else {
      ssh_message_reply_default(message);
    }
    ssh_message_free(message);
  }

  return authenticated;
}

ssh_channel openChannel(ssh_session session) {
  ssh_message message;
  ssh_channel channel = nullptr;

  while ((message = ssh_message_get(session)) != nullptr) {
    if (ssh_message_type(message) == SSH_REQUEST_CHANNEL_OPEN &&
        ssh_message_subtype(message) == SSH_CHANNEL_SESSION) {
      channel = ssh_message_channel_request_open_reply_accept(message);
      ssh_message_free(message);
      break;
    }
    ssh_message_reply_default(message);
    ssh_message_free(message);
  }
  return channel;
}

bool ptyRequest(ssh_session session) {
  ssh_message message;
  bool shell_opened = false;

  while ((message = ssh_message_get(session)) != nullptr) {
    if (ssh_message_type(message) == SSH_REQUEST_CHANNEL) {
      if (ssh_message_subtype(message) == SSH_CHANNEL_REQUEST_SHELL ||
          ssh_message_subtype(message) == SSH_CHANNEL_REQUEST_PTY) {

        shell_opened = true;
        ssh_message_channel_request_reply_success(message);
        bool is_shell =
            (ssh_message_subtype(message) == SSH_CHANNEL_REQUEST_SHELL);

        ssh_message_free(message);
        if (is_shell)
          break;
        continue;
      }
    }
    ssh_message_reply_default(message);
    ssh_message_free(message);
  }
  return shell_opened;
}

std::vector<std::string> tokenize(const std::string &str) {
  std::vector<std::string> tokens;
  std::stringstream ss(str);
  std::string token;
  while (ss >> token)
    tokens.push_back(token);
  return tokens;
}

void processCommand(ssh_channel channel, const std::string &cmd,
                    bool &keepRunning) {
  auto tokens = tokenize(cmd);
  if (tokens.empty())
    return;

  const std::string &action = tokens[0];

  if (action == "exit" || action == "quit") {
    keepRunning = false;
    return;
  }

  if (action == "help") {
    std::string h = "Comandos Disponiveis:\r\n"
                    "  set timeout <secs>\r\n"
                    "  set max_connections <num>\r\n"
                    "  status\r\n"
                    "  exit\r\n";
    ssh_channel_write(channel, h.c_str(), h.size());
    return;
  }

  if (action == "status") {
    std::stringstream ss;
    ss << "Configuracoes Atuais:\r\n"
       << " - Timeout: " << Config::getInstance().getClientTimeout() << "s\r\n"
       << " - Max Conexoes: " << Config::getInstance().getMaxConnections()
       << "\r\n";
    std::string s = ss.str();
    ssh_channel_write(channel, s.c_str(), s.size());
    return;
  }

  if (action == "set" && tokens.size() == 3) {
    try {
      if (tokens[1] == "timeout") {
        int val = std::stoi(tokens[2]);
        Config::getInstance().setClientTimeout(val);
        ssh_channel_write(channel, "OK: Timeout atualizado.\r\n", 25);
      } else if (tokens[1] == "max_connections") {
        int val = std::stoi(tokens[2]);
        Config::getInstance().setMaxConnections(val);
        ssh_channel_write(channel, "OK: Limite de conexoes atualizado.\r\n",
                          35);
      } else {
        ssh_channel_write(channel, "Erro: Parametro desconhecido.\r\n", 31);
      }
    } catch (...) {
      ssh_channel_write(channel, "Erro: Valor numerico invalido.\r\n", 32);
    }
    return;
  }

  ssh_channel_write(channel, "Comando desconhecido. Digite 'help'.\r\n", 38);
}

void shell(ssh_channel channel, models::FileState &fileState) {
  std::string welcome = "\r\n=== Desafio Admin Shell ===\r\nDigite 'help' para "
                        "ver os comandos.\r\n> ";
  ssh_channel_write(channel, welcome.c_str(), welcome.size());

  char buffer[256];
  std::string current_cmd;
  bool keepRunning = true;

  while (keepRunning && ssh_channel_is_open(channel) &&
         !ssh_channel_is_eof(channel)) {
    int nbytes = ssh_channel_read(channel, buffer, sizeof(buffer), 0);
    if (nbytes <= 0)
      break;

    std::vector<uint8_t> data(buffer, buffer + nbytes);
    FileManager::write(fileState, data);

    for (int i = 0; i < nbytes && keepRunning; i++) {
      if (buffer[i] == '\r' || buffer[i] == '\n') {
        if (!current_cmd.empty()) {
          ssh_channel_write(channel, "\r\n", 2);
          processCommand(channel, current_cmd, keepRunning);
          current_cmd.clear();
        }
        if (keepRunning && ssh_channel_is_open(channel)) {
          ssh_channel_write(channel, "\r\n> ", 4);
        }
      } else if (buffer[i] == 127 || buffer[i] == '\b') {
        if (!current_cmd.empty()) {
          current_cmd.pop_back();
          ssh_channel_write(channel, "\b \b", 3);
        }
      } else {
        if (current_cmd.size() < 1024) {
          current_cmd += buffer[i];
          ssh_channel_write(channel, &buffer[i], 1);
        }
      }
    }
  }
}

} // namespace SSHFunc
} // namespace core
