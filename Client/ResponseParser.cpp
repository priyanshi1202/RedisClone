#include "ResponseParser.h"
#include <iostream>
#include <sstream>
#include <unistd.h>
#include <cstdlib>
#include <sys/socket.h>
#include <sys/types.h>

static bool readChar(int sockfd, char &c)
{
    ssize_t r = recv(sockfd, &c, 1, 0);
    return (r == 1);
}
static std::string readLine(int sockfd)
{
    std::string line;
    char c;
    while (readChar(sockfd, c))
    {
        if (c == '\r')
        {
            // expect '\n' next; read and break
            readChar(sockfd, c);
            break;
        }
        line.push_back(c);
    }
    return line;
}
std::string ResponseParser::parseResponse(int sockfd)
{
    char prefix;
    if (!readChar(sockfd, prefix))
    {
        return (" (Error) No response or connection closed\n");
    }
    switch (prefix)
    {
    case '+':
        return parseSimpleString(sockfd);
    case '-':
        return parseSimpleError(sockfd);
    case ':':
        return parseInteger(sockfd);
    case '$':
        return parseBulkString(sockfd);
    case '*':
        return parseArray(sockfd);
    default:
        return (" (Error) Unkwown reply type.");
    }
}

std::string ResponseParser::parseSimpleString(int sockfd)
{
    return readLine(sockfd);
}
std::string ResponseParser::parseSimpleError(int sockfd)
{
    return ("(Error)" + readLine(sockfd));
}
std::string ResponseParser::parseInteger(int sockfd)
{
    return readLine(sockfd);
}
std::string ResponseParser::parseBulkString(int sockfd)
{
    // de-quote and parse
    std::string lenStr = readLine(sockfd);
    int length = std::stoi(lenStr);
    if (length == -1)
    {
        return "(nil)";
    }
    std::string bulk;
    bulk.resize(length);
    int totalRead = 0;
    while (totalRead < length)
    {
        ssize_t r = recv(sockfd, &bulk[totalRead], length - totalRead, 0);
        if (r <= 0)
        {
            return (" (Error) Incomplete bulk data.");
        }
        totalRead += r; // update total bytes read
    }
    // consume trailing clrf
    char dummy;
    readChar(sockfd, dummy); // '\r' read the cr
    readChar(sockfd, dummy); // '\n' read the lf

    return bulk;
}
std::string ResponseParser::parseArray(int sockfd)
{
    std::string countStr = readLine(sockfd);
    int count = std::stoi(countStr);
    if (count == -1)
    {
        return "(nil)";
    }
    std::ostringstream oss;
    for (int i = 0; i < count; ++i)
    {
        oss << parseResponse(sockfd) << "\n";
        if (i != count - 1)
        {
            oss << "\n";
        }
    }
    return oss.str();
}