#ifndef INCLUDE_CHATCLIENT_CLIENT_HPP
#define INCLUDE_CHATCLIENT_CLIENT_HPP

#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <cstring>
#include <unistd.h>

class Client
{
public:
    Client() = default;

    ~Client()
    {
        disconnect();
    }

public:
    void connect(const std::string &address, const int port)
    {
        const char *hostaddr{address.c_str()};
        hostent *server;
        server = gethostbyname(hostaddr);
        if (server == NULL)
        {
            std::cout << "Host " << address << " could not be found." << std::endl;
            return; // TODO: throw exception or return negative status code
        }

        /*
         * Create a socket point
         * AF_INET - IPv4 Internet protocols (alternative: AF_UNIX: local communication)
         * SOCK_STREAM - Provides sequenced, reliable, two-way, connection-based (TCP) (alternative: UDP: SOCK_DGRAM)
         */
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0)
        // socket could not be created successfully
        {
            std::cout << "Socket creation failed" << std::endl;
            return; // TODO: throw exception or return negative status code
        }
        m_sockfd = sockfd;

        sockaddr_in server_addr;
        bzero((char *)&server_addr, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        std::memcpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);
        server_addr.sin_port = htons(port);

        const sockaddr *ccc = reinterpret_cast<sockaddr *>(&server_addr);
        int res = ::connect(m_sockfd, ccc, sizeof(*ccc));
        if (res < 0)
        {
            std::cout << "Connection to " << address << " on port " << port << " failed." << std::endl;
            return; // TODO: throw exception or return negative status code
        }

        std::cout << "Connected to " << address << " on port " << port << std::endl;
    }

    void echo()
    {
        if (m_sockfd == -1)
        {
            std::cout << "Not connected to a server." << std::endl;
            return; // TODO: throw exception or return negative status code
        }

        char recvbuffer[256];
        char sendbuffer[256];
        while (true)
        // can only be broken by interrupt signal or error
        {
            std::cout << "Please enter the message: ";
            std::cin.getline(sendbuffer, 255);
            int n = write(m_sockfd, sendbuffer, strlen(sendbuffer));
            if (n < 0)
            {
                std::cout << "Error writing to socket" << std::endl;
                break;
            }

            int m = read(m_sockfd, recvbuffer, 255);
            if (m < 0)
            {
                std::cout << "Error reading from socket" << std::endl;
                break;
            }

            std::cout << "Response: " << std::string(recvbuffer, m) << std::endl;
        }
    }

    void disconnect()
    {
        if (m_sockfd != -1)
        {
            close(m_sockfd);
            m_sockfd = -1;
        }
    }

private:
    int m_sockfd{-1}; // socket file descriptor, will be set in connect()
};

#endif // INCLUDE_CHATCLIENT_CLIENT_HPP
