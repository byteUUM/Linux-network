#include <iostream>
#include <memory>
#include "UdpServer.hpp"
#include "InetAddr.hpp"
#include "Route.hpp"
int main(int argc,char* argv[])
{
    if(argc<2)
    {
        //LOG(Level::FATAL)<<"input error";
        std::cerr<<"Usage"<<argv[0]<<"port"<<std::endl;
        return 1;
    }
    std::string port = argv[1];

    // auto f = [&](string& word,InetAddr& addr)->string{
    //     return dict.Translate(word,addr);
    // UdpServer us((uint16_t)stoi(port),f);
    // });
    //路由
    Route rt;
    //通信
    unique_ptr<UdpServer> us = make_unique<UdpServer>((uint16_t)stoi(port),[&](int socketfd){
        rt.Handler(socketfd);
    });
    // UdpServer us((uint16_t)stoi(port),[&](int socketfd){
    //     rt.Handler(socketfd);
    // });
    us->Init();
    us->Start();
    return 0;
}