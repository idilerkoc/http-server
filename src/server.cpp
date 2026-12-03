#include "server.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <cerrno>
#include <cstdint>
#include <system_error>

using namespace std;

namespace {
    [[noreturn]] void throwErrno(const char* what) {
        throw system_error(errno, generic_category(), what);
    }
}

Server::Server(int port, int backlog) 
: listenSocket(::socket(AF_INET, SOCK_STREAM, 0)), port(port) {
    if (listenSocket.getDescriptor() == -1) {
        throwErrno("socket");
    }

    const int fd = listenSocket.getDescriptor();

    int enable = 1;

    if (::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(enable)) == -1) {
        throwErrno("setsockopt(SO_REUSEADDR)");
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<uint16_t>(port));
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (::bind(fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == -1) {
        throwErrno("bind");
    }

    if (::listen(fd, backlog) == -1) {
        throwErrno("listen");
    }
}

Socket Server::acceptClient() {
    while (true) {
        const int result = ::accept(listenSocket.getDescriptor(), nullptr, nullptr);

        if (result != -1) {
            return Socket(result);
        }

        else if (errno == EINTR) continue;

        else {
            throwErrno("accept");
        }
    }
}

int Server::getPort() const {return port;}


