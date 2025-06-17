#include "Reactor.hpp"
#include "Listener.hpp"
int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        LOG(Level::FATAL) << "Usage server and port";
        exit(USAGE_ERRO);
    }
    //创建监听类
    uint16_t port = stoi(argv[1]);
    shared_ptr<Connection> conn(make_shared<Listen>(port));
    
    //创建反应堆
    unique_ptr<Reactor> reactor(make_unique<Reactor>());
    reactor->AddConnection(conn);
    reactor->Start();

    return 0;
}
