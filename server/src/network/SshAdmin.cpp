/**
 * @file SshAdmin.cpp
 * @brief Implementação da lógica de gerenciamento SSH Admin.
 */

#include "SshAdmin.hpp"
#include "core/Config.hpp"
#include "core/SSHFunc.hpp"
#include <iostream>
#include <libssh/libssh.h>
#include <string>

namespace network {
namespace SshAdmin {

void handle(std::unique_ptr<models::Client> client) {
  int32_t fd, ret;
  ssh_channel channel;
  ssh_bind sshbind = ssh_bind_new();
  ssh_session session = ssh_new();

  ssh_bind_options_set(sshbind, SSH_BIND_OPTIONS_RSAKEY,
                       core::Config::getInstance().getSshKeyPath().c_str());

  std::cout << "[srv] Nova sessão SSH detectada de "
            << client->getIdentification() << std::endl;

  fd = client->getHandle();
  client->releaseHandle();

  ret = ssh_bind_accept_fd(sshbind, session, fd);
  if (ret == SSH_ERROR) {
    std::cerr << "[srv] Erro ao aceitar FD: " << ssh_get_error(sshbind)
              << std::endl;
    ssh_free(session);
    ssh_bind_free(sshbind);
    return;
  }

  ret = ssh_handle_key_exchange(session);
  if (ret != SSH_OK) {
    std::cerr << "[srv] Erro no Key Exchange: " << ssh_get_error(session)
              << std::endl;
    ssh_free(session);
    ssh_bind_free(sshbind);
    return;
  }

  if (core::SSHFunc::authenticate(session)) {
    std::cout << "[srv] Admin autenticado." << std::endl;

    channel = core::SSHFunc::openChannel(session);
    if (channel) {
      if (core::SSHFunc::ptyRequest(session)) {
        core::SSHFunc::shell(channel, client->getFileState());
      }

      ssh_channel_send_eof(channel);
      ssh_channel_close(channel);
      ssh_channel_free(channel);
    }
  } else {
    std::cerr << "[srv] Falha de autenticação SSH." << std::endl;
  }

  std::cout << "[srv] Sessão Admin encerrada." << std::endl;
  ssh_disconnect(session);
  ssh_free(session);
  ssh_bind_free(sshbind);
}

} // namespace SshAdmin
} // namespace network
