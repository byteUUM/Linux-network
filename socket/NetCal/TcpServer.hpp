#pragma once
#include <iostream>
#include <functional>
#include <sys/types.h>
#include <unistd.h>
#include <memory>
#include "Log.hpp"
#include "Common.hpp"
#include "InetAddr.hpp"
#include "Socket.hpp"
using namespace SocketMoudule;
using namespace my_log;
using ioservice_t = function<void(shared_ptr<Socket> &socket, InetAddr &addr)>;
class TcpServer
{
public:
    TcpServer(uint16_t port, ioservice_t service)
        : _port(port), _service(service), _isrunning(false), _listensockptr(make_unique<TcpSocket>())
    {
        _listensockptr->BuildTcpServerMoudule(_port);
        Start();
    }
    void Start()
    {
        _isrunning = true;
        while(_isrunning)
        {
            InetAddr addr;//(_port);
            auto sock = _listensockptr->Accept(&addr);
            if(sock == nullptr) continue;
            LOG(Level::INFO)<<addr.stringaddr()<<"accept success...";
            pid_t pid = fork();
            if(pid < 0)
            {
                LOG(Level::FATAL)<<"fork fail";
                exit(FORK_ERRO);
            }
            if(pid == 0)
            {
                if(fork()>0)
                    exit(SUCCESS);
                _service(sock,addr);
                sock->Close();
                exit(SUCCESS);
            }
            else
            {
                sock->Close();
            }
        }
    }

private:
    uint16_t _port;
    ioservice_t _service;
    unique_ptr<Socket> _listensockptr;
    bool _isrunning;
};