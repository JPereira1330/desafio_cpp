/**
 * @file Config.hpp
 * @brief Singleton responsável pelo carregamento e gerenciamento das configurações do sistema.
 */

#pragma once

#include <cstdint>
#include <string>

namespace core {

/**
 * @class Config
 * @brief Gerencia as configurações lidas do arquivo server.cfg.
 */
class Config {
public:
  /**
   * @brief Retorna a instância única do singleton.
   * @return Referência para a instância de Config.
   */
  static Config &getInstance();

  Config(const Config &) = delete;
  Config &operator=(const Config &) = delete;

  uint16_t getPort() const { return port; }
  size_t getFileMaxBytes() const { return fileMaxBytes; }
  size_t getClientTimeout() const { return clientTimeout; }
  void setClientTimeout(size_t t) { clientTimeout = t; }

  size_t getMaxConnections() const { return maxConnections; }
  void setMaxConnections(size_t m) { maxConnections = m; }

  std::string getFilePrefix() const { return filePrefix; }
  std::string getSshKeyPath() const { return sshKeyPath; }

private:
  Config();
  
  /**
   * @brief Carrega as configurações do arquivo server.cfg.
   */
  void load();

  /**
   * @brief Remove espaços em branco das extremidades de uma string.
   */
  std::string trim(const std::string &str);

  /**
   * @brief Atualiza um campo específico de configuração.
   */
  void updateField(const std::string &key, const std::string &value);

  /**
   * @brief Converte uma string para inteiro de forma segura.
   */
  int parseSafeInt(const std::string &key, const std::string &value);

  uint16_t port;
  std::string filePrefix;
  std::string sshKeyPath;
  size_t fileMaxBytes;
  size_t clientTimeout;
  size_t maxConnections;
};

} // namespace core