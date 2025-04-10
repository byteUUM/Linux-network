#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <strings.h>
#include <arpa/inet.h>
int main(int num, char *str[])
{
    if (num < 3)
    {
        std::cout << "input error";
        return 1;
    }
    int socketfd = socket(AF_INET, SOCK_DGRAM, 0);
    std::string ip = str[1];
    std::string port = str[2];
    struct sockaddr_in peer;
    peer.sin_family = AF_INET;
    peer.sin_port = htons(std::stoi(port));
    peer.sin_addr.s_addr = inet_addr(ip.c_str());
    while (true)
    {
        std::string message;
        std::getline(std::cin, message);
        sendto(socketfd, message.c_str(), sizeof(message), 0, (const sockaddr *)&peer, sizeof(peer));
    }
    return 0;
}