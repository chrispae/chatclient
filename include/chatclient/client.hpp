#ifndef INCLUDE_CHATCLIENT_CLIENT_HPP
#define INCLUDE_CHATCLIENT_CLIENT_HPP

#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

class Client
{
public:
    Client() = default;
    ~Client() = default;

public:
    void connect(const std::string &address, const int port)
    {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0)
        {
            // Handle error
            std::cout << "Socket creation failed" << std::endl;
            return;
        }

        sockaddr_in server_addr;
        struct hostent *server;
        const char *addr = address.c_str();
        server = gethostbyname(addr);
        if (server == NULL)
        {
            std::cout << "No such host" << std::endl;
            return;
        }

        bzero((char *)&server_addr, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        bcopy((char *)server->h_addr,
              (char *)&server_addr.sin_addr.s_addr,
              server->h_length);
        server_addr.sin_port = htons(port);

        const sockaddr *ccc = (struct sockaddr *)&server_addr;
        int res = ::connect(sockfd, ccc, sizeof(*ccc));
        std::cout << "Connect result: " << res << std::endl;
    }
};

#endif // INCLUDE_CHATCLIENT_CLIENT_HPP
