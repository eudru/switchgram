#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>

#ifndef inet_pton
#define inet_pton(family, source, destination) \
    InetPtonA((family), (source), (destination))
#endif
