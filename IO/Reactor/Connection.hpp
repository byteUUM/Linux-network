#pragma once
#include <memory>
#include <sys/epoll.h>
#include "Socket.hpp"
class Reactor;
using namespace SocketModule;
class Connection
{
public:
    Connection()
    {

    }
    void SetEvents(uint32_t events)
    {
        _events = events;
    }
    uint32_t GetEvents()
    {
        return _events;   
    }
    void SetOwner(Reactor* owner)
    {
        _owner = owner;
    }
    Reactor* GetOwner()
    {
        return _owner;
    }
    virtual void Recver() = 0;
    virtual void Sender() = 0;
    virtual int GetFd() = 0;
private:
    uint32_t _events;
    Reactor* _owner;
};