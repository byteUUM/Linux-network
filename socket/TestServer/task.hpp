#include "http.h"
#include "server.hpp"

class Task
{
public:
    Task(int clientfd)
        :_clientfd(clientfd)
    {

    }

    void task()
    {
        while(true)
        {
            // 接收报文
            char buffer[1024];
            int n = recv(_clientfd,buffer,sizeof(buffer)-1,0);
            if(n<=0)
            {
                //客户端退出或读取错误
                close(_clientfd);
                return;
            }
            else
            {
                _recvBuffer += buffer;
            }
            // 报文完整性检查，并提取一个完整报文
            // 省略......

            // 解包，这里应该从_recvBuffer中提取单个完整的报文，这里就省略
            _http.Deserilize(_recvBuffer);
            // 业务分发处理（本质填_http._rsp成员）
            // ......

            // 封包
            string out;
            _sendBuffer += _http.Serilize(out);
            // 发送报文
            send(_clientfd,_sendBuffer.c_str(),_sendBuffer.size(),0);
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