// query processor - part of query handler - gets results from query uses logic (or, and)

#ifndef QUERY_PROCESSOR_H
#define QUERY_PROCESSOR_H

#include <vector>
#include <string>
#include <sstream>
#include <random>
#include <unordered_map>
#include <set>
#include "../database/index.h"
#include "../utils/utils.h"

class Query_Processor
{
    typedef std::unordered_map<std::string, json_article> Documents;

private:
    Index *theIndex;//pointer to the index
    std::unordered_map<std::string, double> queryResults;//map of search results and their ranking scores
    Documents *theDocs;//pointer to the article files map for print ease and other data

public:
    Query_Processor(Index &, Documents &);//constructor
    ~Query_Processor();//destructor
    void processQuery(std::string);//processes the input search
    vector<std::pair<json_article, double>> searchResults();//returns top 15 search results
    json_article randomArticle();//where the random search actually happens, returns a random article from map
};



#endif