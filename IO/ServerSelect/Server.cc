#include "ServerSelect.hpp"
int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        LOG(Level::FATAL) << "Usage add port";
        exit(USAGE_ERRO);
    }
    unique_ptr<TcpServer> ts=make_unique<TcpServer>(stoi(argv[1]));
    ts->Start(nullptr);
}