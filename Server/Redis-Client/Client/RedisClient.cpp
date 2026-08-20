/*
establish tcp connection to redis client -
berkeley socket to open tcp connection
IPv4 and IPv6 "getaddrinfo"

Implements:
    connectToServer() + Estillishes the connection.
    sendCommand() → Sends a command over the socket.
    disconnect() + Closes the socket when finished.
*/

#include "RedisClient.h"

RedisClient::RedisClient(const std::string &host, int port) : host(host), port(port), sockfd(-1) {}

RedisClient::~RedisClient()
{
    disconnect();
}

bool RedisClient::connnectToServer()
{
    struct addrinfo hints, *res = nullptr;
    std::memset(&hints, 0, sizeof(hints)); // clearing the hint structure using memset
    hints.ai_family = AF_UNSPEC;           // allowing IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;       // TCP using socketstream

    std::string portStr = std::to_string(port);
    int err = getaddrinfo(host.c_str(), portStr.c_str(), &hints, &res); // resolving address
    if (err != 0)
    {
        std::cerr << "getaddrinfo" << gai_strerror(err) << "\n"; // print error if present
        return false;
    }
    // we are getting a linked list of others info structure so we iterate through it and try to connect to each one until we succeed
    for (auto p = res; p != nullptr; p = p->ai_next)
    {
        sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol); // creating a socket
        if (sockfd == -1)
            continue;
        if (connect(sockfd, p->ai_addr, p->ai_addrlen) == 0)
        {          // attempting connection
            break; // break if attempt is successful
        }
        close(sockfd);
        sockfd = -1;
    }
    freeaddrinfo(res);
    if (sockfd == -1)
    {
        std::cerr << "Could not connect to " << host << ":" << port << "\n";
        return false;
    }
    return true;
}

void RedisClient::disconnect()
{
    if (sockfd != -1)
    {
        close(sockfd);
        sockfd = -1;
    }
}

int RedisClient::getSocketFD() const
{
    return sockfd;
}

bool RedisClient::sendCommand(const std::string &command)
{
    if (sockfd == -1)
        return false;

    ssize_t sent = send(sockfd, command.c_str(), command.size(), 0);
    return (sent == (ssize_t)command.size());
}