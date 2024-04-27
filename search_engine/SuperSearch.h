
#ifndef SUPERSEARCH_H
#define SUPERSEARCH_H

#include <string>
#include <iostream>
#include <chrono>
#include <thread>
#include <cstdio>
#include <filesystem>
#include <random>

#include "../database/index_handler.h"
#include "../search_engine/query_processor.h"

class SuperSearch
{
private:
    std::string command;// cli string 1
    std::string args;// cli string 2
    std::string jsonFolderName;// folder to read from
    Index_Handler theIndex;// the index
    Query_Processor queryProcessor;// query processor
    json_article *artPtr;//ptr to the map of docs
    std::chrono::high_resolution_clock::time_point startTime;//session timer
    size_t searchs;//search count
    size_t luckys;//random search count
    size_t reads;//articles user has read
    bool ui;//whether ui has been activated or not (used for cli)

public:
    SuperSearch(std::string);//default constructor, requires 1 cli
    SuperSearch(std::string, std::string);//constructor for 2 cli
    ~SuperSearch();//destructor
    void startUI();//start ui
    void buildDataBaseJSON();//build index from json
    void performQuery(std::string);//perform a seacrh with this string
    void saveIndexToDisk();//saves index to file
    void buildIndexFromDisk();//builds from file
    void clearData();//clears data
    void feelinLucky();//random search
    void printStats();//print out for stats
};

#endif