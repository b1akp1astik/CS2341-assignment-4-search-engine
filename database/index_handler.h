//(indexer) parses files and puts in database

#ifndef INDEX_HANDLER_H
#define INDEX_HANDLER_H

#include <string>
#include <iostream>
#include <sstream>
#include <algorithm>
#include "index.h"
#include "document_parser.h"

class Index_Handler
{
    typedef std::unordered_map<std::string, json_article> Documents;
    typedef std::unordered_map<std::string, size_t> wordMap;

private:
    Index theIndex;//the index struct
    Document_Parser theDocParser;//doc parser class
    size_t orgs;//count of orgs
    size_t people;//count of people
    size_t words;//count of words
    wordMap wordCounts;//count of word appeearamces
    wordMap orgCounts;//count of org appearences
    wordMap peopleCounts;//count of person appearences

public:
    Index_Handler();
    ~Index_Handler();
    void buildIndex(std::string);//builds the index from json folder at passed string
    void printStats();//prints some stats
    Index &accessIndex();//passes index by reference
    Documents &getDocs();   //passes the docs by reference
    void saveToDisk(std::string, std::string);//function to save trees and articles to disk
    void buildFromDisk(std::string, std::string);//builds the articles and trees from disk
    void clearIndex();//clears data
    void printDoc(std::string);//prints an article from the passed string
    size_t wordCount();//these return counts
    size_t orgCount();
    size_t personCount();
    std::vector<std::pair<std::string, size_t>> topWords(int);//these return the most common
    std::vector<std::pair<std::string, size_t>> topOrgs(int);
    std::vector<std::pair<std::string, size_t>> topPeople(int);
};

#endif