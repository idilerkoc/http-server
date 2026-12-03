#ifndef SERVER_H
#define SERVER_H

#include "socket.h"

class Server {
    public:
        explicit Server(int port, int backlog = 128);

        // Remove the copy assignment
        Server& operator=(const Server&) = delete;

        // Remove the copy constructor
        Server(const Server&) = delete;

        Socket acceptClient();

        int getPort() const;
    
    private:
        Socket listenSocket;
        int port;
};

#endif