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
#include "../database/index.h"
#include "../utils/utils.h"

class Document_Parser
{
    typedef std::unordered_map<std::string, json_article> Documents;
    typedef std::unordered_map<std::string, size_t> wordMap;

private:
    stop_words stopwords;
    size_t totalFiles;
    size_t filesProcessed;
    size_t wordsProcessed;
    size_t wordCount;
    Index *theIndex;
    wordMap *wordCounts;
    Documents documents;

public:
    Document_Parser(Index &, wordMap &);
    ~Document_Parser();

    size_t processDocuments(std::string);

    void buildDocument(const std::string &);

    Documents &getDocs();

    void saveDocsToDisk(std::string);

    void loadDocsFromDisk(std::string);

    std::string getStats();

    void printDoc(std::string);
};

Document_Parser::Document_Parser(Index &i, wordMap &w)
    : totalFiles{0}, filesProcessed{0}, wordsProcessed(0), wordCount{0}, theIndex{&i}, wordCounts{&w}
{
}

Document_Parser::~Document_Parser()
{
}

size_t Document_Parser::processDocuments(std::string folderName)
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
    return wordCounts->size();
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
    wordMap curr;
    double wordCount = 0;
    while (iss >> word)
    {
        wordCount++;
        utils::clean(word);
        if (stopwords.stopWords.find(word) == stopwords.stopWords.end())
        {
            Porter2Stemmer::stem(word);
            theIndex->words.insert(word, uuid);
            if (curr.count(word) > 0)
            {
                curr[word]++;
            }
            else
            {
                curr[word] = 1;
            }
            wordsProcessed++;
        }
    }
    documents[uuid].wordCount = wordCount;
    for (const auto &pair : curr)
    {
        word = pair.first;
        if (wordCounts->count(word) > 0)
        {
            wordCounts->operator[](word)++;
        }
        else
        {
            wordCounts->operator[](word) = 1;
        }
    }

    filesProcessed++;
}

Document_Parser::Documents &Document_Parser::getDocs()
{
    return documents;
}

void Document_Parser::saveDocsToDisk(std::string fileName)
{
    std::ofstream out(fileName);
    if (!out.is_open())
    {
        std::cout << "Error: Unable to open file " << fileName << std::endl;
        return;
    }

    for (const auto &docs : documents)
    {
        out << docs.first << std::endl;
        json_article curr = docs.second;
        out << curr.filename << std::endl
            << curr.author << std::endl
            << curr.title << std::endl
            << curr.wordCount << std::endl;
        for (const auto &people : curr.people)
        {
            std::string person = people;
            utils::cleanSpec(person);
            out << person << " ";
        }
        out << std::endl;
        for (const auto &orgs : curr.orgs)
        {
            std::string org = orgs;
            utils::cleanSpec(org);
            out << org << " ";
        }
        out << std::endl;
    }

    out.close();
}

void Document_Parser::loadDocsFromDisk(std::string fileName)
{
    this->totalFiles = 0;
    documents.clear();
    std::ifstream in(fileName);
    if (!in.is_open())
    {
        std::cout << "Error: Unable to open file " << fileName << std::endl;
        return;
    }
    while (!in.eof())
    {
        json_article curr;
        std::getline(in, curr.id);
        std::string id = curr.id;
        std::getline(in, curr.filename);
        std::getline(in, curr.author);
        std::getline(in, curr.title);
        std::string dbl;
        std::getline(in, dbl);
        if(in.eof()){
            break;
        }
        curr.wordCount = stoi(dbl);

        std::string line;
        std::getline(in, line);
        std::istringstream peopleiss(line);
        std::string word;
        while (peopleiss >> word)
        {
            curr.people.push_back(word);
        }
        std::getline(in, line);
        std::istringstream orgiss(line);
        while (orgiss >> word)
        {
            curr.orgs.push_back(word);
        }

        if (id.empty() == false)
        {
            documents.emplace(curr.id, curr);
            totalFiles++;
        }
    }
}

std::string Document_Parser::getStats()
{
    return "Files Processed: " + std::to_string(filesProcessed) + "\n" + "Words Processed: " + std::to_string(wordsProcessed);
}

void Document_Parser::printDoc(std::string docID)
{
    json_article curr = documents[docID];
    system("clear");
    cout << "// File name: " << curr.filename << std::endl;
    cout << "Title: " << curr.title << std::endl;
    cout << "Author: " << curr.author << std::endl;

    std::ifstream in;
    in.open(curr.filename);
    if (!in.is_open())
    {
        std::cout << "Error opening " << curr.filename << "\n";
    }
    rapidjson::IStreamWrapper isw(in);
    rapidjson::Document d;
    d.ParseStream(isw);
    std::cout << d["text"].GetString() << std::endl;
}

#endif