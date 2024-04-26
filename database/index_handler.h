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
#include "index.h"
#include "document_parser.h"


class Index_Handler
{
    typedef std::unordered_map<std::string, json_article> Documents;

private:
    Index theIndex;
    Document_Parser theDocParser;
    size_t orgs;
    size_t people;
    size_t words;
public:
    Index_Handler();
    ~Index_Handler();
    void buildIndex(std::string);
    void printStats();
    Index& accessIndex();
    Documents& getDocs();
    void saveToDisk(std::string, std::string);
    void buildFromDisk(std::string, std::string);
    void clearIndex();
    void printDoc(std::string);
    size_t wordCount();
    size_t orgCount();
    size_t personCount();
    std::string mostCommonWord();
    std::string mostCommonOrg();
    std::string mostCommonPerson();
};

Index_Handler::Index_Handler()
: theDocParser{theIndex}, orgs{0}, people{0}, words{0}
{
}

Index_Handler::~Index_Handler()
{
}

void Index_Handler::buildIndex(std::string folderName){
    clearIndex();
    words = theDocParser.processDocuments(folderName);
    for(const auto &docs : theDocParser.getDocs()){
        for(const auto &orgs : docs.second.orgs){
            std::string org = orgs;
            utils::cleanSpec(org);
            theIndex.orgs.insert(org, docs.first);
            this->orgs++;
        }
        for(const auto &peop : docs.second.people){
            std::string person = peop;
            utils::cleanSpec(person);
            theIndex.people.insert(person, docs.first);
            this->people++;
        }
    }

    theIndex.words.setInverseDocFreq(theDocParser.getDocs().size());
    theIndex.people.setInverseDocFreq(theDocParser.getDocs().size());
    theIndex.orgs.setInverseDocFreq(theDocParser.getDocs().size());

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

void Index_Handler::saveToDisk(std::string treeFile, std::string docsFile){
    theIndex.words.saveToDisk(treeFile);
    theDocParser.saveDocsToDisk(docsFile);
}

void Index_Handler::buildFromDisk(std::string treeFile, std::string docsFile){
    clearIndex();
    theDocParser.loadDocsFromDisk(docsFile);
    words = theIndex.buildFromDisk(treeFile);

    for(const auto &docs : theDocParser.getDocs()){
        for(const auto &orgs : docs.second.orgs){
            std::string org = orgs;
            utils::cleanSpec(org);
            theIndex.orgs.insert(org, docs.first);
            this->orgs++;
        }
        for(const auto &peop : docs.second.people){
            std::string person = peop;
            utils::cleanSpec(person);
            theIndex.people.insert(person, docs.first);
            this->people++;
        }
    }
    theIndex.people.setInverseDocFreq(theDocParser.getDocs().size());
    theIndex.orgs.setInverseDocFreq(theDocParser.getDocs().size());

}

void Index_Handler::clearIndex(){
    words = 0;
    people = 0;
    orgs = 0;
    theIndex.words.makeEmpty();
    theIndex.orgs.makeEmpty();
    theIndex.people.makeEmpty();
}

void Index_Handler::printDoc(std::string uuid){
    theDocParser.printDoc(uuid);
}

size_t Index_Handler::wordCount(){
    return words;
}
size_t Index_Handler::orgCount(){
    return orgs;
}
size_t Index_Handler::personCount(){
    return people;
}

#endif