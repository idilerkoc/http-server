#include "socket.h"

#include <unistd.h>

Socket::Socket(int descriptor) : descriptor(descriptor) {}

Socket::~Socket() {
    if (descriptor != -1) {
        ::close(descriptor);
    }
}

// Move constructor
Socket::Socket(Socket&& other) noexcept : descriptor(other.descriptor) {
    other.descriptor = -1;
}

// Move assignment
Socket& Socket::operator=(Socket&& other) noexcept {
    if (this == &other) return *this;
    if (descriptor != -1) {::close(descriptor);}
    descriptor = other.descriptor;
    other.descriptor = -1;

    return *this;
}

int Socket::getDescriptor() const {return descriptor;}
