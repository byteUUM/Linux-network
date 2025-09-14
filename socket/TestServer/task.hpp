#include "http.h"
#include <iostream>

class Task
{
public:
    Task(int clientfd)
        : _clientfd(clientfd)
    {
    }
    void test1()
    {
        //_http.setText();
        if (_http._req._uri == errofile)
        {
            _http.setCode(404);
        }
        // else if()
        //{}
        else
        {
            _http.setCode(200);
        }
        for (auto [key, val] : _http._req._head_data)
        {
            _http._rsp._head_data[key] = val;
        }
        return;
    }
    void task()
    {
        while (true)
        {
            // 接收报文
            char buffer[1024];
            int n = recv(_clientfd, buffer, sizeof(buffer) - 1, 0);
            if (n <= 0)
            {
                // 客户端退出或读取错误
                close(_clientfd);
                return;
            }
            else
            {
                buffer[n] = '\0';
                std::cout << "Client Request@ \n"
                          << buffer;
                _recvBuffer += buffer;
            }
            // 报文完整性检查，并提取一个完整报文
            // 省略......

            // 解包，这里应该从_recvBuffer中提取单个完整的报文，这里就省略
            _http.Deserilize(_recvBuffer);
            std::cout<<"解包完成"<<std::endl;
            // 业务分发处理（本质填_http._rsp成员）
            // ......
            test1();
            std::cout<<"work完成"<<std::endl;
            // 封包
            string out;
            _http.Serilize(out);
            std::cout<<"封包完成"<<std::endl;
            _sendBuffer += out;
            // 发送报文
            std::cout << "\n"
                      << "Server Response@ \n"
                      << _sendBuffer << std::endl;
            send(_clientfd, _sendBuffer.c_str(), _sendBuffer.size(), 0);
        }
    }

private:
    Http _http;
    // 发送缓冲区
    string _sendBuffer;
    // 接收缓冲区
    string _recvBuffer;
    int _clientfd;
};