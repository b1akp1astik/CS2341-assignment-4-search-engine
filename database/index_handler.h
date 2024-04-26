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
    Index& accessIndex();
    Documents& getDocs();
    void saveToDisk(std::string, std::string);
    void buildFromDisk(std::string, std::string);
    void clearIndex();
    void printDoc(std::string);
    size_t wordCount();
    size_t orgCount();
    size_t personCount();
    std::vector<std::pair<std::string,size_t>> topWords(int);
    std::vector<std::pair<std::string,size_t>> topOrgs(int);
    std::vector<std::pair<std::string,size_t>> topPeople(int);
};

Index_Handler::Index_Handler()
: theDocParser{theIndex,wordCounts}, orgs{0}, people{0}, words{0}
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
            if(orgCounts.count(org) > 0){
            orgCounts[org]++;
            }
            else{orgCounts[org]=1;}
        }
        for(const auto &peop : docs.second.people){
            std::string person = peop;
            utils::cleanSpec(person);
            theIndex.people.insert(person, docs.first);
            this->people++;
            if(peopleCounts.count(person) > 0){
            peopleCounts[person]++;
            }
            else{peopleCounts[person]=1;}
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
    wordCounts = theIndex.words.getWordMap();

    for(const auto &docs : theDocParser.getDocs()){
        for(const auto &orgs : docs.second.orgs){
            std::string org = orgs;
            utils::cleanSpec(org);
            theIndex.orgs.insert(org, docs.first);
            this->orgs++;
            if(orgCounts.count(org) > 0){
            orgCounts[org]++;
            }
            else{orgCounts[org]=1;}
        }
        for(const auto &peop : docs.second.people){
            std::string person = peop;
            utils::cleanSpec(person);
            theIndex.people.insert(person, docs.first);
            this->people++;
            if(peopleCounts.count(person) > 0){
            peopleCounts[person]++;
            }
            else{peopleCounts[person]=1;}
        }
    }
    theIndex.people.setInverseDocFreq(theDocParser.getDocs().size());
    theIndex.orgs.setInverseDocFreq(theDocParser.getDocs().size());

}

void Index_Handler::clearIndex(){
    words = 0;
    people = 0;
    orgs = 0;
    wordCounts.clear();
    peopleCounts.clear();
    orgCounts.clear();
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

std::vector<std::pair<std::string,size_t>> Index_Handler::topWords(int x){
    std::vector<std::pair<std::string,size_t>> topFive;
    std::copy(wordCounts.begin(), wordCounts.end(), std::back_inserter(topFive));
    std::sort(topFive.begin(), topFive.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
              topFive.resize(x);
              return topFive;
}

std::vector<std::pair<std::string,size_t>> Index_Handler::topOrgs(int x){
    std::vector<std::pair<std::string,size_t>> topFive;
    std::copy(orgCounts.begin(), orgCounts.end(), std::back_inserter(topFive));
    std::sort(topFive.begin(), topFive.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
              topFive.resize(x);
              return topFive;
}

std::vector<std::pair<std::string,size_t>> Index_Handler::topPeople(int x){
    std::vector<std::pair<std::string,size_t>> topFive;
    std::copy(peopleCounts.begin(), peopleCounts.end(), std::back_inserter(topFive));
    std::sort(topFive.begin(), topFive.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
              topFive.resize(x);
              return topFive;
}

#endif