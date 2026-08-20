/*
stuff i need -
1 command line args parsing - parse the args that we see in terminal from the client side
tokenise and make them ready to send to our server(not implemented but redis's server)
optional commands -
-h host info
-p for port, default - 127.0.0.1 6379
if no args, launch interactive REPL mode

2 object-oriented programming -
RedisClient - handle network connections(using socket),
commandHandler- for parsing the inputs,
ResponseParser,
ConnectionManager,
CLI

3 establish tcp connection to redis client -
berkeley socket to open tcp connection
IPv4 and IPv6 "getaddrinfo"

4 parsing and command formatiing (command handler)
split user input  (tokenise and handle)- echo etc
convert into RESP format

5 handling redis responses(response parser)
read server responses and parse them according to RESP protocol
+OK, -Error, etc

6 implement interactive REPL (CLI)
run loop: user input, valid redis commands, send commands to server, display responses
support: help, quit (as built in)

7 main cpp file: parse command line arguments, instantate client, launch in repl mode

stuff i will use-
Socket programming, protocol handling, oop principles, CLI development
 */

#include <iostream>
#include "CLI.h"
#include <string>
int main(int argc, char *argv[])
{
    std::string host = "127.0.0.1";
    int port = 6379;
    int i = 1; // for while loop

    std::vector<std::string> commandArgs;

    // parse command line args for -h and -p
    while (i < argc)
    {
        std::string arg = argv[i];
        if (arg == "-h" && i + 1 < argc)
        { // -h 127.0.0.1
            host = argv[++i];
        }
        else if (arg == "-p" && i + 1 < argc)
        {                                // -p 6380
            port = std::stoi(argv[++i]); // stoi to format arg as integer
        }
        else
        {
            // remaining args
            while (i < argc)
            {
                commandArgs.push_back(argv[i]);
                ++i;
            }
            break;
        }
        ++i;
    }
    // handle repl and one shot command modes
    CLI cli(host, port);

    cli.run(commandArgs); // launch REPL mode if no command is given

    return 0;
}