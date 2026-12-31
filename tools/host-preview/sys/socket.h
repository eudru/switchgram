#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>

#include <cstddef>

// POSIX takes byte buffers; Winsock spells its byte parameter as char*.
inline int send(SOCKET socket, const void* buffer, std::size_t length,
                int flags) {
    return ::send(socket, static_cast<const char*>(buffer),
                  static_cast<int>(length), flags);
}
inline int recv(SOCKET socket, void* buffer, std::size_t length, int flags) {
    return ::recv(socket, static_cast<char*>(buffer),
                  static_cast<int>(length), flags);
}
