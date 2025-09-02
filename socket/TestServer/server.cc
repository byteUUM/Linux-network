#include "server.hpp"
#include <memory>
int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cout<<"Usage "<<argv[0]<<" port"<<std::endl;
        return 1;
    }
    std::unique_ptr<Server> sv(new Server(std::stoi(argv[1])));
    sv->Run();
    return 0;
}