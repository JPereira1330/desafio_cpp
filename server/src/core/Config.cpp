/**
 * @file Config.cpp
 * @brief Implementação dos métodos da classe Config.
 */

#include "Config.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

#define TAG_PORT "PORT"
#define TAG_FILE_PREFIX "FILE_PREFIX"
#define TAG_FILE_MAX_BYTES "FILE_MAX_BYTES"
#define TAG_CLIENT_TIMEOUT "CLIENT_TIMEOUT"
#define TAG_MAX_CONNECTIONS "MAX_CONNECTIONS"
#define TAG_SSH_KEY_PATH "SSH_KEY_PATH"

namespace core {

Config &Config::getInstance() {
  static Config instance;
  return instance;
}

Config::Config()
    : port(8080), filePrefix("LOG_"), sshKeyPath("server_rsa"), fileMaxBytes(1024),
      clientTimeout(30), maxConnections(100) {
  try {
    load();
  } catch (const std::exception &e) {
    std::cerr << "[srv] Critical error: " << e.what() << std::endl;
    throw;
  }
}

void Config::load() {
  std::string line;
  std::string key, value;
  std::ifstream file("server.cfg");
  if (!file.is_open()) {
    throw std::runtime_error("Could not open configuration file: server.cfg");
  }

  while (std::getline(file, line)) {
    size_t delimiterPos = line.find('=');
    if (delimiterPos == std::string::npos)
      continue;

    key = trim(line.substr(0, delimiterPos));
    value = trim(line.substr(delimiterPos + 1));

    if (!key.empty()) {
      updateField(key, value);
    }
  }
}

void Config::updateField(const std::string &key, const std::string &value) {
  if (key == TAG_PORT) {
    port = static_cast<uint16_t>(parseSafeInt(key, value));
  } else if (key == TAG_FILE_PREFIX) {
    filePrefix = value;
  } else if (key == TAG_FILE_MAX_BYTES) {
    fileMaxBytes = static_cast<size_t>(parseSafeInt(key, value));
  } else if (key == TAG_CLIENT_TIMEOUT) {
    clientTimeout = static_cast<size_t>(parseSafeInt(key, value));
  } else if (key == TAG_MAX_CONNECTIONS) {
    maxConnections = static_cast<size_t>(parseSafeInt(key, value));
  } else if (key == TAG_SSH_KEY_PATH) {
    sshKeyPath = value;
  }
}

int Config::parseSafeInt(const std::string &key, const std::string &value) {
  try {
    return std::stoi(value);
  } catch (...) {
    throw std::runtime_error("Invalid numeric value for " + key + ": " + value);
  }
}

std::string Config::trim(const std::string &str) {
  size_t first = str.find_first_not_of(" \t\r\n");
  if (first == std::string::npos)
    return "";
  size_t last = str.find_last_not_of(" \t\r\n");
  return str.substr(first, (last - first + 1));
}

} // namespace core
