/**
 * @file FileManager.cpp
 * @brief Implementação dos serviços de gerenciamento de arquivos.
 */

#include "FileManager.hpp"
#include "Config.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace core {
namespace FileManager {

std::string generateFileName(models::FileState &state) {
  std::stringstream ss;
  ss << Config::getInstance().getFilePrefix() << state.identifier << "_"
     << state.baseTimestamp << "_" << std::setfill('0') << std::setw(4)
     << state.sequence << ".log";
  return ss.str();
}

void createNewFile(models::FileState &state) {
  std::stringstream ss;
  std::filesystem::create_directories("logs");

  if (state.baseTimestamp.empty()) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  now.time_since_epoch()) %
              1000;

    ss << std::put_time(std::localtime(&in_time_t), "%Y%m%d%H%M%S")
       << std::setfill('0') << std::setw(3) << ms.count();
    state.baseTimestamp = ss.str();
  }

  state.currentFileName = "logs/" + generateFileName(state);
  state.stream.open(state.currentFileName, std::ios::binary | std::ios::out);
  if (!state.stream.is_open()) {
    std::cerr << "[FileManager] Erro ao criar arquivo: "
              << state.currentFileName
              << " (verifique permissoes de escrita na pasta logs/)"
              << std::endl;
    return;
  }
  state.currentSizeBytes = 0;
  state.sequence++;
}

void write(models::FileState &state, const std::vector<uint8_t> &data) {
  if (data.empty())
    return;

  size_t maxBytes = Config::getInstance().getFileMaxBytes();
  size_t dataOffset = 0;
  size_t dataRemaining = data.size();

  while (dataRemaining > 0) {
    if (!state.stream.is_open()) {
      createNewFile(state);
    }

    size_t spaceLeft = maxBytes - state.currentSizeBytes;

    if (spaceLeft == 0) {
      state.stream.close();
      createNewFile(state);
      spaceLeft = maxBytes;
    }

    size_t bytesToWrite = std::min(dataRemaining, spaceLeft);

    state.stream.write(reinterpret_cast<const char *>(data.data() + dataOffset),
                       bytesToWrite);
    state.stream.flush();

    state.currentSizeBytes += bytesToWrite;
    dataOffset += bytesToWrite;
    dataRemaining -= bytesToWrite;
  }
}

void close(models::FileState &state) {
  if (state.stream.is_open()) {
    state.stream.close();
  }
}

} // namespace FileManager
} // namespace core
