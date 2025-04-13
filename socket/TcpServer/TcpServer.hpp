#pragma once
#include <iostream>
#include <functional>
#include "InetAddr.hpp"
#include "Log.hpp"
using namespace my_log;
using func_t = function<void()>;
class TcpServer
{
public:
    TcpServer(uint16_t port,func_t func)
    :_port(port),_listenfd(-1),_func(func),_isrunning(false)
    {}
    void Init()
    {
        //套接字文件
        _listenfd = socket(AF_INET,SOCK_STREAM,0);
        if(_listenfd < 0)
        {
            LOG(Level::FATAL)<<"listen socket fial ";
        }

    }
    void Run()
    {

    }
private:
    uint16_t _port;
    int _listenfd;
    func_t _func;
    bool _isrunning;
};