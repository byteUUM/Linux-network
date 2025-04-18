#pragma once
#include <iostream>
#include <jsoncpp/json/json.h>
#include <string>
#include <functional>
#include "Socket.hpp"
#include "InetAddr.hpp"
using namespace SocketMoudule;
using namespace std;
class Request
{
public:
    Request() {}
    Request(int x, int y, char oper)
        : _x(x), _y(y), _oper(oper)
    {
    }
    string Serialize()
    {
        Json::Value data;
        data["x"] = _x;
        data["y"] = _y;
        data["oper"] = _oper;
        Json::FastWriter writer;
        return writer.write(data);
    }
    void DeSerialize(string &message)
    {
        Json::Value data;
        Json::Reader reader;
        reader.parse(message, data);
        _x = data["x"].asInt();
        _y = data["y"].asInt();
        _oper = data["_oper"].asInt();
    }
    int X() { return _x; }
    int Y() { return _y; }
    char Oper() { return _oper; }

private:
    int _x;
    int _y;
    char _oper;
};
class Response
{
public:
    Response(int result, int code)
        : _result(result), _code(code)
    {
    }
    string Serialize()
    {
        Json::Value data;
        data["result"] = _result;
        data["code"] = _code;
        Json::FastWriter writer;
        return writer.write(data);
    }
    void DeSerialize(string &message)
    {
        Json::Value data;
        Json::Reader reader;
        reader.parse(message, data);
        _result = data["result"].asInt();
        _code = data["code"].asBool();
    }
    int Result() { return _result; }
    bool Code() { return _code; }
    void SetResult(int ret) { _result = ret; }
    void SetCode(bool f) { _code = f; }

private:
    int _result;
    int _code;
};
static const char *sep = "\r\n";
using func_t = function<Response(Request &)>;
class Protocol
{
public:
    Protocol(func_t func)
    :_func(func)
    {
    }
    string EnCode(string &jsonstr)
    {
        size_t len = jsonstr.size();
        return to_string(len) + sep + jsonstr + sep;
    }
    bool DeCode(string &buffer, string *package)
    {
        int pos = buffer.find(sep);
        if (pos == string::npos)
            return false;
        string lenStr = buffer.substr(0, pos);
        int lenTarget = lenStr.size() + stoi(lenStr) + 2 * sizeof(sep);
        if (buffer.size() < lenTarget)
            return false;
        *package = buffer.substr(pos + sizeof(sep), stoi(lenStr));
        buffer.erase(0, lenTarget);
        return true;
    }
    void GetRequest(shared_ptr<Socket> &sock, InetAddr &addr)
    {
        LOG(Level::INFO)<<"GetRequest";
        while (true)
        {
            string json_package;
            int n = sock->Recv(&json_package);
            if (n == 0)
            {
                LOG(Level::INFO) << "client " << addr.tostring_ip() << " exit";
                break;
            }
            else if (n < 0)
            {
                LOG(Level::WARING) << "Recv fail";
                break;
            }
            else
            {
                // 解报包
                string json_str;
                int f = DeCode(json_package, &json_str);
                if (!f)
                    continue;
                // 反序列化
                Request req;
                req.DeSerialize(json_str);
                // 处理
                Response resp = _func(req);
                // 序列化
                string send_str = resp.Serialize();
                // 加报头
                send_str = EnCode(json_str);
                // 发送
                sock->Send(send_str);
            }
        }
    }

private:
    func_t _func;
};