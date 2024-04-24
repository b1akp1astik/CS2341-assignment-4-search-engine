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

#include "index.h"
#include "document_parser.h"


class Index_Handler
{
    typedef std::unordered_map<std::string, json_article> Documents;

private:
    Index theIndex;
    Document_Parser theDocParser;
public:
    Index_Handler();
    ~Index_Handler();
    void buildIndex(std::string);
    void printStats();
    Index& accessIndex();
    Documents& getDocs();
};

Index_Handler::Index_Handler()
: theDocParser{theIndex}
{
}

Index_Handler::~Index_Handler()
{
}

void Index_Handler::buildIndex(std::string folderName){
    theIndex.words.makeEmpty();
    theIndex.orgs.makeEmpty();
    theIndex.people.makeEmpty();
    theDocParser.processDocuments(folderName);
    for(const auto &docs : theDocParser.getDocs()){
        for(const auto &orgs : docs.second.orgs){
            theIndex.orgs.insert(orgs, docs.first);
        }
        for(const auto &peop : docs.second.people){
            theIndex.people.insert(peop, docs.first);
        }
    }
}

void Index_Handler::printStats(){
    std::string stats = theDocParser.getStats();
    std::cout << stats << std::endl;
}


Index& Index_Handler::accessIndex(){
    return theIndex;
}

Index_Handler::Documents& Index_Handler::getDocs(){
    return theDocParser.getDocs();
}


#endif