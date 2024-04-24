// query handler - parses words (parsing algorithm). has qp. acceses db

/*The document parser is responsible for the following tasks:
 Processing each news article in the corpus. The dataset contains one news article per file. Each
document is in JSON format. Processing of an article involves the following steps:
 Removing stopwords from the articles. Stopwords are common words that appear in text but that
provide little useful information with respect to the value of a document relative to a query
because of the commonality of the words. Example stop words include “a”, “the”, and “if”. One
possible list of stop words to use for this project can be found at http://www.webconfs.com/stop-
 words.php . You may use other stop word lists you find online.
 Stemming words. Stemming (https://en.wikipedia.org/wiki/Stemming) refers to removing certain
grammatical modifications to words. For instance, the stemmed version of “running” may be
“run”. For this project, you may make use of any previously implemented stemming algorithm
that you can find online.
■ One such algorithm is the Porter Stemming algorithm. More information as well as
implementations can be found at http://tartarus.org/~martin/PorterStemmer/ .
■ Another option is http://www.oleandersolutions.com/stemming/stemming.html.
■ C ++ implementation of Porter 2: https://bitbucket.org/smassung/porter2_stemmer/src .
 Computing/maintaining information for relevancy ranking. You’ll have to design and implement some
algorithm to determine how to rank the results that will be returned from the execution of a query. You can
make use of metadata provided, important words in the articles (look up term-frequency/inverse
document frequency metric), and/or a combination of several metrics.*/

#ifndef DOCUMENT_PARSER_H
#define DOCUMENT_PARSER_H

#include <string>
#include <unordered_map>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <fstream>
#include "../rapidjson/document.h"
#include "../rapidjson/istreamwrapper.h"
#include "stop_words.h"
#include "json_article.h"
#include "index.h"
#include "../porter2_stemmer/porter2_stemmer.h"

class Document_Parser
{
    typedef std::unordered_map<std::string, json_article> Documents;

private:
    stop_words stopwords;
    size_t totalFiles;
    size_t filesProcessed;
    size_t wordsProcessed;
    Index *theIndex;
    Documents documents;
    // todo: double inverseDocumentFrequency = log10(double(totalFiles) / docsThatContainWord);

public:
    Document_Parser(Index &);
    ~Document_Parser();

    void processDocuments(std::string);

    void buildDocument(const std::string &);

    Documents &getDocs();

    std::string getStats();

    void toLower(std::string &);

    void strip(std::string &);

    void clean(std::string &);
};

Document_Parser::Document_Parser(Index &i)
    : totalFiles{0}, filesProcessed{0}, wordsProcessed(0), theIndex{&i}
{
}

Document_Parser::~Document_Parser()
{
}

void Document_Parser::processDocuments(std::string folderName)
{

    totalFiles = 0;
    std::filesystem::path directory(folderName);
    for (const auto &entry : std::filesystem::recursive_directory_iterator(directory))
    {
        // check if entry.path() is a file
        if (std::filesystem::is_regular_file(entry.path()) && entry.path().extension() == ".json")
        {
            buildDocument(entry.path().string());
            totalFiles++;
        }
    }
}

void Document_Parser::buildDocument(const std::string &fileName)
{
    std::ifstream in;
    in.open(fileName);
    if (!in.is_open())
    {
        std::cout << "Error opening " << fileName << "\n";
    }
    rapidjson::IStreamWrapper isw(in);
    rapidjson::Document d;
    d.ParseStream(isw);

    std::string uuid = d["uuid"].GetString();
    std::string title = d["title"].GetString();
    std::string author = d["author"].GetString();

    std::vector<std::string> orgs;

    auto orgstemp = d["entities"]["organizations"].GetArray();
    for (auto &o : orgstemp)
    {
        orgs.emplace_back(o["name"].GetString());
    }

    std::vector<std::string> people;

    auto peoptemp = d["entities"]["persons"].GetArray();
    for (auto &p : peoptemp)
    {
        people.emplace_back(p["name"].GetString());
    }

    documents[uuid] = {
        .id = uuid,
        .filename = fileName,
        .author = author,
        .title = title,
        .people = people,
        .orgs = orgs};

    std::string text = d["text"].GetString();

    std::istringstream iss(text);
    std::string word;

    while (iss >> word)
    {
        clean(word);
        if (stopwords.stopWords.find(word) == stopwords.stopWords.end())
        {
            Porter2Stemmer::stem(word);
            theIndex->words.insert(word, uuid);
            wordsProcessed++;
        }
    }

    filesProcessed++;
}

Document_Parser::Documents &Document_Parser::getDocs()
{
    return documents;
}

std::string Document_Parser::getStats()
{
    return "Files Processed: " + std::to_string(filesProcessed) + "\n" + "Words Processed: " + std::to_string(wordsProcessed);
}

void Document_Parser::toLower(std::string &s)
{
    for (char &i : s)
    {
        i = tolower(i);
    }
}

void Document_Parser::strip(std::string &s)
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

void Document_Parser::clean(std::string &s)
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

#endif