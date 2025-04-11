#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Log.hpp"
#include "InetAddr.hpp"
using namespace std;
using namespace my_log;
class Route
{
private:
    void Push(InetAddr peer)
    {
        for (auto val : _data)
        {
            if (val == peer)
                return;
        }
        _data.push_back(peer);
        LOG(Level::INFO)<<peer.tostring_ip()<<'|'<<peer.tostring_port()<<" online";
    }
    bool Pop()
    {
        return true;
    }

public:
    Route()
    {
    }
    void Handler(int socketfd)
    {
        // 收各个客户端发来的消息
        sockaddr_in peer;
        socklen_t len = sizeof(peer);
        char buffer[1024];
        int n = recvfrom(socketfd, buffer, sizeof(buffer), 0, (sockaddr *)&peer, &len);
        buffer[n] = '\0';
        InetAddr peer_addr(peer);
        Push(peer_addr);
        // 处理信息，信息回显
        string send_message = peer_addr.tostring_ip() + " | " + peer_addr.tostring_port() + ": ";
        send_message += buffer;
        cout<<send_message<<endl;
        // 发给所有在线的客户端
        for (auto val : _data)
        {
            if(val == peer) continue;
            sendto(socketfd, send_message.c_str(), send_message.size(), 0, (sockaddr *)&val.getaddr(), sizeof(peer_addr));
        }
    }
    ~Route()
    {
    }

private:
    vector<InetAddr> _data;
    int _socketfd;
    // InetAddr _addr;
};