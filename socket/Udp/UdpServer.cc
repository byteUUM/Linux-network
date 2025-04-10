#include <iostream>
#include "UdpServer.hpp"

int main(int num,char* str[])
{
    if(num<3)
    {
        LOG(Level::FATAL)<<"input error";
        return 1;
    }
    std::string ip = str[1];
    std::string port = str[2];

    UdpServer us(std::stoi(port),ip);
    us.Init();
    us.Start();
    return 0;
}