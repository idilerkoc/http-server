#ifndef SOCKET_H
#define SOCKET_H

class Socket {
    public:
        explicit Socket(int descriptor);
        ~Socket();

        // Move constructor
        Socket(Socket&& other) noexcept;

        // Move assignment
        Socket& operator=(Socket&& other) noexcept;

        // Remove the copy assignment
        Socket& operator=(const Socket&) = delete;

        // Remove the copy constructor
        Socket(const Socket&) = delete;

        // Getter for the descriptor of a socket
        int getDescriptor() const;
    
    private:
        int descriptor;
};

#endif