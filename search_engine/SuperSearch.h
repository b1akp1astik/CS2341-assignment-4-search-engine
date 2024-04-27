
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
    std::string command;
    std::string args;
    std::string jsonFolderName;
    Index_Handler theIndex;
    Query_Processor queryProcessor;
    json_article *artPtr;
    std::chrono::high_resolution_clock::time_point startTime;
    size_t searchs;
    size_t luckys;
    size_t reads;
    bool ui;

public:
    SuperSearch(std::string);
    SuperSearch(std::string, std::string);
    ~SuperSearch();
    void startUI();
    void buildDataBaseJSON();
    void performQuery(std::string);
    void saveIndexToDisk();
    void buildIndexFromDisk();
    void clearData();
    void feelinLucky();
    void printStats();
};

#endif