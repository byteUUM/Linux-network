#pragma once
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string>
#include <iostream>
#include <unistd.h>
#include "Common.hpp"
#include "Log.hpp"
// 守护进程
using namespace my_log;
const std::string file = "/dev/null";
void Daemon(int nochdir, int noclose)
{
    signal(SIGCHLD, SIG_IGN);
    signal(SIGPIPE, SIG_IGN);
    if (fork() > 0)
        exit(SUCCESS);
    setsid();
    if (nochdir == 0)
    {
        chdir("/");
    }
    if (nochdir == 0)
    {
        int fd = open(file.c_str(), O_RDWR);
        if (fd < 0)
        {
            LOG(Level::FATAL) << "open " << file << " fail";
            exit(OPEN_ERRO);
        }
        dup2(fd, 0);
        dup2(fd, 1);
        dup2(fd, 3);
        close(fd);
    }
}