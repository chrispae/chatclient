#include "chatclient/client.hpp"

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        std::cout << "Usage: " << argv[0] << " <address> <port>" << std::endl;
        return 1;
    }

    std::string address = argv[1];
    int port{std::stoi(argv[2])};

    Client client;
    client.connect(address, port);
    client.echo();
    return 0;
}
