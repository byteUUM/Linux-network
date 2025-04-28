#include "Http.hpp"
#include "Log.hpp"
#include "Common.hpp"
using namespace my_log;
int main(int argc,char* argv[])
{
    if(argc != 2)
    {
        LOG(Level::FATAL)<<"Usage add port";
        exit(USAGE_ERRO);
    }
    unique_ptr<Http> server(make_unique<Http>(stoi(argv[1])));
    server->Start();
}
