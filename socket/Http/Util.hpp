#pragma once
#include <fstream>
#include <iostream>
#include <string>
using namespace std;
class Util
{
public:
    static bool GetOneline(string &target, string *out, const string &sep)
    {
        int pos = target.find(sep);
        if (pos == string::npos)
        {
            return false;
        }
        *out = target.substr(0, pos);
        target.erase(0, pos + sep.size());
        return true;
    }
    static bool ReadFileContent(string& file,string* out)
    {
        ifstream in(file);
        if(!in.is_open())
        {
            return false;
        }
        string line;
        while(getline(in,line))
        {
            *out += line;
        }
        in.close();
        return true;
    }
private:
};