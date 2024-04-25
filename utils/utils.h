#ifndef UTILS_H
#define UTILS_H

#include <string>
#include "../utils/porter2_stemmer/porter2_stemmer.h"
#include "../utils/stop_words.h"
#include "../utils/json_article.h"
#include "../utils/rapidjson/document.h"
#include "../utils/rapidjson/istreamwrapper.h"

namespace utils {

    void toLower(std::string &s)
{
    for (char &i : s)
    {
        i = tolower(i);
    }
}

void strip(std::string &s)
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

void clean(std::string &s)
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

void cleanSpec(std::string &s){
    std::string newString;
    for (char &it : s)
    {
        if (std::isalpha(it))
        {
            newString += tolower(it);
        }
        else if(it == '-' || it == ' ' || it == '_'){
            newString += '-';
        }
    }
    s = newString;
}

}

#endif // UTILS_H