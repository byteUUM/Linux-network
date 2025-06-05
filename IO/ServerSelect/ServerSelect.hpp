#include "Common.hpp"
#include "Socket.hpp"
#include <memory>
#include <wait.h>
#include <functional>
#include <sys/select.h>
#define FDSIZE 1024
int const fd_default = -1;
using namespace SocketMoudule;
using ioservice_t = function<void(shared_ptr<Socket> &, InetAddr &)>;
class TcpServer
{
public:
    TcpServer(uint16_t port)
        : _port(port), _listensockptr(make_unique<TcpSocket>(port)), _isrunning(false)
    {
        _listensockptr->BuildTcpServerMoudule(_port);
        for (int i = 0; i < FDSIZE; i++)
            _fd_array[i] = fd_default;
        _fd_array[0] = _listensockptr->Fd();
    }
    void SolveAccept()
    {
        InetAddr client;
        auto sock = _listensockptr->Accept(&client);
        for (int i = 0; i < FDSIZE; i++)
        {
            if (_fd_array[i] == fd_default)
            {
                _fd_array[i] = sock->Fd();
                LOG(Level::INFO)<<"accept success fd = "<<sock->Fd();
                break;
            }
            else
            {
                if (i == FDSIZE - 1)
                {
                    LOG(Level::WARING) << "fd fill...";
                    sock->Close();
                }
            }
        }
    }
    void SolveRead(int fd)
    {
        char buffer[1024];
        int n = recv(fd, buffer, sizeof(buffer) - 1, 0);
        if (n == 0)
        {
            _fd_array[fd] = fd_default;
            close(fd);
            cout << "client " << fd << " out..." << endl;
        }
        else if (n < 0)
        {
            _fd_array[fd] = fd_default;
            close(fd);
            cout << "client " << fd << "recv fail" << endl;
        }
        else
        {
            buffer[n] = '\0';
            cout << "client say@: " << buffer <<endl;
        }
    }
    void Start(ioservice_t callout)
    {
        _isrunning = true;
        while (_isrunning)
        {
            fd_set rfds;
            FD_ZERO(&rfds);
            int maxfd = -1;
            for (int i = 0; i < FDSIZE; i++)
            {
                if (_fd_array[i] != fd_default)
                    FD_SET(_fd_array[i], &rfds);
                maxfd = max(maxfd, _fd_array[i]);
            }
            timeval tm = {2, 0};
            int n = select(maxfd + 1, &rfds, nullptr, nullptr, &tm);
            if (n < 0)
            {
                perror("select fail\n");
                exit(SELECT_ERRO);
            }
            else if (n == 0)
            {
                cout << "overtime..." << endl;
            }
            else
            {
                if (FD_ISSET(_fd_array[0], &rfds))
                {
                    SolveAccept();
                }
                for (int i = 1; i < maxfd + 1; i++)
                {
                    if (_fd_array[i] == fd_default)
                        continue;
                    if (FD_ISSET(_fd_array[i], &rfds))
                        SolveRead(_fd_array[i]);
                }
            }
            // SolveFd(fd);
            //  InetAddr client;
            //  auto sock = _listensockptr->Accept(&client);
            //  if (sock == nullptr)
            //  {
            //      LOG(Level::WARING) << "client accept fail";
            //      continue;
            //  }
            //  int id = fork();
            //  if (id < 0)
            //  {
            //      LOG(Level::FATAL) << "fork fail";
            //      exit(FORK_ERRO);
            //  }
            //  else if (id == 0)
            //  {
            //      _listensockptr->Close();
            //      if (fork() > 0)
            //          exit(SUCCESS);
            //      callout(sock,client);
            //      exit(SUCCESS);
            //  }
            //  else
            //  {
            //      sock->Close();
            //      waitpid(id,nullptr,0);
            //  }
        }
    }

private:
    uint16_t _port;
    unique_ptr<Socket> _listensockptr;
    bool _isrunning;
    int _fd_array[FDSIZE];
};