#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <vector>
#include <string>
#include <sstream>
class CommandHandler
{
public:
    // split command into tokens
    static std::vector<std::string> splitArgs(const std::string &input);
    // RESP command using args
    static std::string buildRESPcommand(const std::vector<std::string> &args);
};

#endif // COMMAND_HANDLER_H