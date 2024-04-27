// query handler - parses words (parsing algorithm). has qp. acceses db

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
    Index *theIndex;//pointer to index
    wordMap *wordCounts;//pointer to most common words
    Documents documents;//the map of article structs with their data and uuids

public:
    Document_Parser(Index &, wordMap &);
    ~Document_Parser();
    size_t processDocuments(std::string);//processes in the json articles
    void buildDocument(const std::string &);//builds the article map
    Documents &getDocs();//passes docs by ref
    void saveDocsToDisk(std::string);//saves them as a text file
    void loadDocsFromDisk(std::string);//loads them from text file
    std::string getStats();//gets some stats
    void printDoc(std::string);//prints out the passed doc
};

#endif