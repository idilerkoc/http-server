#include <iostream>
#include <string>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <cerrno>
#include <system_error>
#include <stdexcept>

#include "server.h"
#include "socket.h"

using namespace std;

int parsePort(const string& port) {
    size_t used = 0;
    int requestedPort = 0;

    try {
        requestedPort = stoi(port, &used);
    }
    catch (const invalid_argument&) {
        throw system_error(make_error_code(errc::invalid_argument),
                           "Invalid port '" + port + "': not a number");
    }
    catch (const out_of_range&) {
        throw system_error(make_error_code(errc::result_out_of_range),
                           "Invalid port '" + port + "': number is far outside the valid range");
    }

    if (used != port.size()) {
        throw system_error(make_error_code(errc::invalid_argument),
                           "Invalid port '" + port + "': contains non-numeric characters");
    }
    if (requestedPort < 1 || requestedPort > 65535) {
        throw system_error(make_error_code(errc::result_out_of_range),
                           "Invalid port '" + port + "': must be between 1 and 65535");
    }
    return requestedPort;
}

int main(int argc, char** argv) {
    
    int port = 8080;

    if (argc > 1) {
        int parsedPort = parsePort((string) argv[1]);
        if (parsedPort == -1) {
            return 1;
        }
        port = parsedPort;
    }

    cout << port << endl;

    return 0;
}