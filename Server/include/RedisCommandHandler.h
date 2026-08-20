#ifndef REDIS_COMMAND_HANDLER_H
#define REDIS_COMMAND_HANDLER_H

#include<string>
class RedisCommandHandler{
    public:
        RedisCommandHandler();
        //process cliesnt;s comand and return resp formatted response
        std::string processCommand(const std::string& commandLine);
};

#endif