//(indexer) parses files and puts in database

/*The index handler, the workhorse of the search engine, is responsible for reading and writing to the index. An
index is an inverted file index which stores references from each index term to the corresponding document(s) in
which those terms exist. The index may also store additional information like term frequencies. It also searches
the inverted file index based on a request from the query processor.
You will create three indices:
1. Create and maintain the main index for terms (words) in the documents.
2. Create and maintain an additional index for ORGANIZATION entities
3. Create and maintain an additional index an index of PERSON entities. */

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
    Index theIndex;
    Document_Parser theDocParser;
    size_t orgs;
    size_t people;
    size_t words;
    wordMap wordCounts;
    wordMap orgCounts;
    wordMap peopleCounts;

public:
    Index_Handler();
    ~Index_Handler();
    void buildIndex(std::string);
    void printStats();
    Index &accessIndex();
    Documents &getDocs();   
    void saveToDisk(std::string, std::string);
    void buildFromDisk(std::string, std::string);
    void clearIndex();
    void printDoc(std::string);
    size_t wordCount();
    size_t orgCount();
    size_t personCount();
    std::vector<std::pair<std::string, size_t>> topWords(int);
    std::vector<std::pair<std::string, size_t>> topOrgs(int);
    std::vector<std::pair<std::string, size_t>> topPeople(int);
};

#endif