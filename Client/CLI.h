#ifndef CLI_H
#define CLI_H

#include <string>
#include "RedisClient.h"
#include "ResponseParser.h"
#include "CommandHandler.h"

class CLI
{
public:
    CLI(const std::string &host, int port); // function call for redis client

    void run(std::vector<std::string> commandArgs);

    void executeCommand(std::vector<std::string> arcommandArgsgs); // execute a single command and print response
private:
    RedisClient redisClient;
    std::string host;
    int port;
};

#endif // CLI_H