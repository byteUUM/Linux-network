#ifndef UDP_SERVER
#define UDP_SERVER
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <strings.h>
#include "Log.hpp"
using namespace std;
using namespace my_log;
class UdpServer
{
public:
    UdpServer(uint16_t port,string ip)
    :_socketfd(-1),_port(port),_ip(ip)
    {}
    void Init()
    {
        _socketfd = socket(AF_INET,SOCK_DGRAM,0);
        if(_socketfd<0)
        {
            LOG(Level::ERROR)<<"socket() fail";
            exit(1);
        }
        else
        {
            LOG(Level::INFO)<<"socket() succee _socketfd:"<<_socketfd;
        }
        struct sockaddr_in sd;
        bzero(&sd,sizeof(sd));
        sd.sin_family = AF_INET;
        sd.sin_port = htons(_port);
        //sd.sin_addr.s_addr = //
    }
    void Start()
    {

    }
    ~UdpServer()
    {}
private:
    int _socketfd;
    uint16_t _port;
    string _ip;
};
#endif