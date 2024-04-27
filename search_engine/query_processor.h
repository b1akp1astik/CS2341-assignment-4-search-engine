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