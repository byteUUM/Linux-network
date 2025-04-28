#pragma once
#include <unordered_map>
#include "Common.hpp"
#include "TcpServer.hpp"
#include "Socket.hpp"
#include "Util.hpp"
using namespace std;
const string blank = " ";
const string mark = "\r\n";
const string kv_mark = ": ";
const string webroot = "./wwwroot";
const string homepage = "index.html";
const string errofile = "404.html";
class HttpRequest
{
public:
    void DecodeRequestLine(string &out)
    {
        stringstream ss(out);
        ss >> _reqWay >> _uri >> _httpVer;
    }
    void Deserialize(string &req)
    {
        string out;
        // 获取请求行//解码头行
        Util::GetOneline(req, &out, mark);
        DecodeRequestLine(out);
        if (_uri == "/")
            _uri = webroot + _uri + homepage;
        else
            _uri = webroot + _uri;
        // 反序列化请求报头
        out.clear();
        Util::GetOneline(req, &out, mark);
        while (out != "")
        {
            int pos = out.find(kv_mark);
            if (pos == string::npos)
            {
                LOG(Level::WARING) << "decode kv fail";
                return;
            }
            _headpage[out.substr(0, pos)] = out.substr(pos + kv_mark.size());
            out.clear();
            Util::GetOneline(req, &out, mark);
        }
        // 空行
        _blankline = "\r\n";
        // 获取请求正文
        _text = req;
    }
    string getUri() { return _uri; }

private:
    string _reqWay;
    string _uri;
    string _httpVer;

    unordered_map<string, string> _headpage;
    string _blankline;
    string _text;
    // 资源文件地址
    // string _filename;
};
class HttpResponse
{
public:
    string Serialize()
    {
        string target_str =
            _httpVer + blank + to_string(_statCode) + blank + _statCodeStr + mark;
        for (auto [k, v] : _headpage)
        {
            target_str += k + kv_mark + v + mark;
        }
        target_str += mark;
        target_str += _text;
        return target_str;
    }
    void SetCode(int code)
    {
        string ret;
        switch (code)
        {
        case 200:
            ret = "SUCCESS";
            break;
        case 404:
            ret = "Not Found";
            break;
        default:
            ret = "UNKNOWN";
        }
        _statCode = code;
        _statCodeStr = ret;
    }
    void SetHeader(const string& key,const string& value)
    {
        auto pos = _headpage.find(key);
        if(pos != _headpage.end())
            return;
        _headpage.insert(make_pair(key,value));
    }
    std::string Uri2Suffix(const std::string &targetfile)
    {
        int pos = targetfile.rfind(".");
        if(pos == string::npos)
        {
            return "text/html";
        }
        string str = targetfile.substr(pos);
        if(str == ".html"||str == ".htm")
            return "text/html";
        else if (str == ".txt")
            return ".txt";
        else if (str==".png")
            return "image/png";
        else if(str == ".jpg"||str == ".jpeg")
            return "image/jpeg";
        else
            //......
        return "";   
    }
    void setTargetFile(string uri)
    {
        _targetfile = uri;
    }
    void MakeResponse()
    {
        _httpVer = "HTTP/1.1";
        bool f = Util::ReadFileContent(_targetfile, &_text);
        if (!f)
        {
            _text = "";
            _targetfile = webroot + "/" + errofile;
            Util::ReadFileContent(_targetfile, &_text);
            SetCode(404);
            SetHeader("Content-Length",to_string(Util::FileSize(_targetfile)));
        }
        else
        {
            SetCode(200);
            SetHeader("Content-Length",to_string(Util::FileSize(_targetfile)));
        }
        SetHeader("Content-Type",Uri2Suffix(_targetfile));
        //Info
        for(auto [a,b] : _headpage)
        {
            cout<<a<<":"<<b<<endl;
        }
    }

    // private:
    string _httpVer;
    int _statCode;
    string _statCodeStr;

    unordered_map<string, string> _headpage;
    string _blankline;
    string _text;
    //
    string _targetfile;
};
class Http
{
public:
    Http(uint16_t port)
        : tcpsv(make_unique<TcpServer>(port))
    {
    }
    void HttpHandlerRequest(shared_ptr<Socket> &sock, InetAddr &client)
    {
        string data;
        // 接收
        sock->Recv(&data);
        // 报文完整性检查
        //......
        // 解包
        HttpRequest req;
        req.Deserialize(data);
        // 业务处理（回调）
        //......
        // 封包
        HttpResponse rsp;
        rsp.setTargetFile(req.getUri());
        rsp.MakeResponse();
        string send_str = rsp.Serialize();
        // 发送
        sock->Send(send_str);
    }
    void Start()
    {
        tcpsv->Start([&](shared_ptr<Socket> &sock, InetAddr &client)
                     { HttpHandlerRequest(sock, client); });
    }

private:
    unique_ptr<TcpServer> tcpsv;
};