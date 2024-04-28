#include "query_processor.h"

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
    std::set<std::string> excludes;
    while (iss >> word)
    {
        if (word[0] == '~')
        {
            word = word.substr(1);
            utils::clean(word);
            if (theIndex->words.contains(word))
            {
                auto temp = theIndex->words[word];
                for (const auto &pair : temp)
                {
                    excludes.insert(pair.first);
                }
            }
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
                    for (auto &pair : results)
                    {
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
                    for (auto &pair : results)
                    {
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
                for (auto &pair : results)
                {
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
            if (!(excludes.empty()))
            {
                for (const auto &uuid : excludes)
                {
                    auto it = queryResults.find(uuid);
                    if (it != queryResults.end())
                    {
                        queryResults.erase(uuid);
                    }
                }
            }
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

json_article Query_Processor::randomArticle()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, theDocs->size() - 1);
    int randomIndex = dist(gen);
    auto it = theDocs->begin();
    std::advance(it, randomIndex);
    return it->second;
}