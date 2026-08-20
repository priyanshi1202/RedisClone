#ifndef REDIS_CLIENT_H
#define REDIS_CLIENT_H

#include <iostream>
#include <string>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>

class RedisClient
{
public:
    RedisClient(const std::string &host, int port);
    ~RedisClient();

    bool connnectToServer();
    void disconnect();
    int getSocketFD() const;
    bool sendCommand(const std::string &command);

private:
    std::string host;
    int port;
    int sockfd;
};

#endif // REDIS_CLIENT_H