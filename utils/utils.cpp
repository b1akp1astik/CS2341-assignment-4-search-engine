#include "utils.h"

void utils::toLower(std::string &s)
{
    for (char &i : s)
    {
        i = tolower(i);
    }
}

void utils::strip(std::string &s)
{
    std::string newString;
    for (auto &it : s)
    {
        if (std::isalpha(it))
        {
            newString += it;
        }
    }
    s = newString;
}

void utils::clean(std::string &s)
{
    std::string newString;
    for (char &it : s)
    {
        if (std::isalpha(it))
        {
            newString += tolower(it);
        }
    }
    s = newString;
}

void utils::cleanSpec(std::string &s)
{
    std::string newString;
    for (char &it : s)
    {
        if (std::isalpha(it))
        {
            newString += tolower(it);
        }
        else if (it == '-' || it == ' ' || it == '_')
        {
            newString += '-';
        }
    }
    s = newString;
}