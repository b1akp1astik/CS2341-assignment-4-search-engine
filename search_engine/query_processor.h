// query processor - part of query handler - gets results from query uses logic (or, and)

/*The query processor is responsible for:
Parsing queries entered by the user of the search engine. For this project, you will start with a simple interface
like google’s search interface where all entered terms need to be in the result. This is equivalent to a logical AND.
Terms that are preceded by a `-` cannot be in the document.
Additional Operators: A query can contain zero or more of the following:
 ORG:<some organization name> - the org operator will search a special index you
maintain related to organizations mentioned in the entity metadata
 PERSON:<some person name> - the person operator will search a special index you
maintain related to persons mentioned in the article’s entity metadata.
 Additional Operator Notes:
 the order of ORG or PERSON doesn’t matter (meaning, you should accept
queries that have them in either order)
 the operators will always be entered in all caps.
 you may assume that neither ORG nor PERSON will be search terms
themselves.
Here are some examples:
 markets
■ This query should return all articles that contain the word markets.
 social network
■ This query should return all articles that contain the words “social” and “network” (doesn’t
have to be as a 2-word phrase)
 social network PERSON:cramer
■ This query should return all articles that contain the words social and network and that
mention cramer as a person entity.
 social network ORG:facebook PERSON:cramer
■ This query should return all articles that contain the words social and network, that have
an entity organization of facebook and that mention cramer as a person entity.
 facebook meta -profits
■ This query should return all articles that contain facebook and meta but that do not
contain the word profits.
Note on ORGs and Person names that consist of multiple words. You can implement them in the following way:
 social network PERSON:Mark PERSON:Zuckerberg
A better query processor that supports AND and OR could be implemented using a parse tree, but that would
require a lot more time to implement.
Ranking the Results. Relevancy ranking refers to organizing the results of a query so that “more relevant”
documents are higher in the result set than less relevant documents. The difficulty here is determining what the
concept of “more relevant” means. One way of calculating relevancy is by using a basic term frequency –
inverse document frequency (tf/idf) statistic. tf/idf is used to determine how important a particular word is to a
document from the corpus. If a word appears frequently in document dt but infrequently in other documents, then
document dt would be ranked higher than another document ds in which a query term appears frequently, but it
also appears frequently in other documents as well. There is quite a bit of other information that you can use to do
relevancy ranking as well such as date of publication of the article, etc.*/

#ifndef QUERY_PROCESSOR_H
#define QUERY_PROCESSOR_H

#include <vector>
#include <string>
#include <sstream>
#include <random>
#include <unordered_map>
#include "../database/index.h"
#include "../utils/utils.h"

class Query_Processor
{
    typedef std::unordered_map<std::string, json_article> Documents;

private:
    Index *theIndex;
    std::unordered_map<std::string, double> queryResults;
    Documents *theDocs;

public:
    Query_Processor(Index &, Documents &);
    ~Query_Processor();
    void processQuery(std::string);
    vector<std::pair<json_article, double>> searchResults();
    json_article randomArticle();
};

Query_Processor::Query_Processor(Index &index, Documents &docs)
    : theIndex{&index}, theDocs{&docs}
{
}

Query_Processor::~Query_Processor()
{
}

void Query_Processor::processQuery(std::string query)
{
    queryResults.clear();
    std::istringstream iss(query);
    std::string word;
    std::unordered_map<std::string, double> results;
    while (iss >> word)
    {
        if (word[0] == '~')
        {
            continue;
        }
        else if (word[3] == ':' || word[6] == ':')
        {
            if (word.substr(0, 4) == "ORG:")
            {
                word = word.substr(4);
                utils::cleanSpec(word);
                if (theIndex->orgs.contains(word))
                {
                    results = theIndex->orgs[word];
                    double idf = log10(theDocs->size() / theIndex->orgs[word].size());
                    for(auto &pair : results){
                        pair.second *= idf;
                    }
                }
            }

            else if (word.substr(0, 7) == "PERSON:")
            {
                word = word.substr(7);
                utils::cleanSpec(word);
                if (theIndex->people.contains(word))
                {
                    results = theIndex->people[word];
                    double idf = log10(theDocs->size() / theIndex->people[word].size());
                    for(auto &pair : results){
                        pair.second *= idf;
                    }
                }
            }
        }
        else
        {
            utils::clean(word);
            Porter2Stemmer::stem(word);
            if (theIndex->words.contains(word))
            {
                results = theIndex->words[word];
                double idf = log10(theDocs->size() / theIndex->words[word].size());
                    for(auto &pair : results){
                        pair.second = (pair.second / double(theDocs->operator[](pair.first).wordCount)) * idf;
                    }
            }
        }
        if (queryResults.empty())
        {
            queryResults = results;
        }
        else
        {
            std::unordered_map<std::string, double> intersection;
            for (const auto &pair : queryResults)
            {
                auto it = results.find(pair.first);
                if (it != results.end())
                {
                    double count = pair.second + it->second;
                    intersection.emplace(it->first, count);
                }
            }
            queryResults = intersection;
        }
    }
}

vector<std::pair<json_article, double>> Query_Processor::searchResults()
{
    vector<std::pair<json_article, double>> results;
    for (const auto &pair : queryResults)
    {
        // json_article thisArticle = theDocs->find(pair.first)->second;
        auto iter = theDocs->find(pair.first);
        if (iter == theDocs->end())
        {
            continue;
        }
        results.push_back(std::make_pair(iter->second, pair.second));
    }
    std::sort(results.begin(), results.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
    return results;
}

json_article Query_Processor::randomArticle(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, theDocs->size() - 1);
    int randomIndex = dist(gen);
    auto it = theDocs->begin();
    std::advance(it, randomIndex);
    return it->second;
}

#endif