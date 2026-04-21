/**
 * @file SshConnection.cpp
 * @brief Implementação do cliente SSH.
 */

#include "SshConnection.hpp"
#include <libssh/libssh.h>
#include <iostream>
#include <string>
#include <vector>
#include <poll.h>
#include <unistd.h>


int startSshConnection(const std::string &host, int port) {
    ssh_session my_ssh_session = NULL;
    ssh_channel channel = NULL;
    int rc;
    const char *password = "admin";
    bool keep_running = true;
    char buffer[4096];

    std::cout << "[SSH Client] Conectando a " << host << ":" << port << "..." << std::endl;

    my_ssh_session = ssh_new();
    if (my_ssh_session == NULL) return EXIT_FAILURE;

    ssh_options_set(my_ssh_session, SSH_OPTIONS_HOST, host.c_str());
    ssh_options_set(my_ssh_session, SSH_OPTIONS_PORT, &port);
    ssh_options_set(my_ssh_session, SSH_OPTIONS_USER, "admin");

    int strict_host_key = 0;
    ssh_options_set(my_ssh_session, SSH_OPTIONS_STRICTHOSTKEYCHECK, &strict_host_key);

    rc = ssh_connect(my_ssh_session);
    if (rc != SSH_OK) {
        std::cerr << "Erro ao conectar: " << ssh_get_error(my_ssh_session) << std::endl;
        ssh_free(my_ssh_session);
        return EXIT_FAILURE;
    }

    rc = ssh_userauth_password(my_ssh_session, NULL, password);
    if (rc != SSH_AUTH_SUCCESS) {
        std::cerr << "Erro na autenticação: " << ssh_get_error(my_ssh_session) << std::endl;
        goto cleanup;
    }

    channel = ssh_channel_new(my_ssh_session);
    if (channel == NULL) goto cleanup;

    if (ssh_channel_open_session(channel) != SSH_OK) goto cleanup;
    
    ssh_channel_request_pty(channel);
    ssh_channel_request_shell(channel);

    std::cout << "[SSH Client] Shell Interativo Iniciado. Digite 'exit' para sair." << std::endl;

    while (keep_running && ssh_channel_is_open(channel) && !ssh_channel_is_eof(channel)) {
        struct pollfd fds[2];
        fds[0].fd = STDIN_FILENO;
        fds[0].events = POLLIN;
        fds[1].fd = ssh_get_fd(my_ssh_session);
        fds[1].events = POLLIN;

        int poll_rc = poll(fds, 2, 100);
        if (poll_rc < 0) break;

        if (ssh_channel_poll(channel, 0) > 0) {
            int nbytes = ssh_channel_read_nonblocking(channel, buffer, sizeof(buffer), 0);
            if (nbytes > 0) {
                std::cout.write(buffer, nbytes);
                std::cout.flush();
            }
        }

        if (fds[0].revents & POLLIN) {
            std::string line;
            if (!std::getline(std::cin, line)) break;
            
            line += "\n";
            ssh_channel_write(channel, line.c_str(), line.size());
            
            if (line == "exit\n" || line == "quit\n") {
                keep_running = false;
            }
        }
    }

    std::cout << "\n[SSH Client] Encerrando sessão..." << std::endl;

cleanup:
    if (channel) {
        ssh_channel_send_eof(channel);
        ssh_channel_close(channel);
        ssh_channel_free(channel);
    }
    if (my_ssh_session) {
        ssh_disconnect(my_ssh_session);
        ssh_free(my_ssh_session);
    }

    return EXIT_SUCCESS;
}