#ifndef JSON_ARTICLE_H
#define JSON_ARTICLE_H

#include <vector>
#include <string>

struct json_article
{
    std::string id;
    std::string filename;
    std::string author;
    std::string title;
    int wordCount;
    std::vector<std::string> people;
    std::vector<std::string> orgs;

};


#endif