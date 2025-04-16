#pragma once
#include <iostream>
#include <pthread.h>
#include <functional>
#include <string>
#include <errno.h>
#include "Log.hpp"
using namespace my_log;
using namespace std;
namespace my_thread
{
    using func_t = std::function<void()>;
    static int count = 1;
    template <typename T = func_t>
    class thread
    {
    private:
        static void *Func(void *p)
        {
            thread<T> *self = (thread<T> *)p;
            self->_isrun = true;
            self->_fun();
            //cout<<"_fun() exit"<<endl;
            return nullptr;
        }
        bool Start()
        {
            if (_isrun)
                return false;
            int n = pthread_create(&_tid, nullptr, &Func, (void *)this);
            if (n != 0)
            {
                perror("pthread_create");
                return false;
            }
            else
                return true;
        }
    public:
        thread(T fun)
            : _fun(fun), _tid(0), _isdetach(false), _isrun(false)
        {
            _name = "thread-" + to_string(count);
            count++;
            Start();
        }
        bool Cancel()
        {
            if(_isrun)
                pthread_cancel(_tid);
            else return false;
            return true;
        }
        bool Detach()
        {
            if (_isdetach)
                return false;
            if(_isrun)
                pthread_detach(_tid);
            _isdetach = true;
            return true;
        }
        void *Join()
        {
            void *ret = nullptr;
            pthread_join(_tid, &ret);
            return ret;
        }
        string getname()
        {
            return _name;
        }
        ~thread()
        {}
    private:
        T _fun;
        pthread_t _tid;
        string _name;
        bool _isdetach;
        bool _isrun;
    };
}