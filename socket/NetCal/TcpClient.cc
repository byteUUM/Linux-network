#include <iostream>
#include <memory>
#include "Common.hpp"
#include "Socket.hpp"
#include "Log.hpp"
using namespace my_log;
using namespace SocketMoudule; 
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        LOG(Level::FATAL)<<"Usage serever's ip and port";
        exit(USAGE_ERRO);
    }
    unique_ptr<Socket> sock =  make_unique<TcpSocket>();
    sock->SocketOrDie();
    sock->Connect(argv[1],stoi(argv[2]));
    while(true)
    {
    //sock->Send()
    }
    return 0;
}