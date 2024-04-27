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