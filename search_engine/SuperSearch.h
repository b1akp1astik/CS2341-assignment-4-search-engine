
#ifndef SUPERSEARCH_H
#define SUPERSEARCH_H

#include <string>
#include <iostream>
#include <chrono>
#include <thread>

#include "../database/index_handler.h"
#include "../search_engine/query_processor.h"
#include "../utils/utils.h"

class SuperSearch
{
private:
    std::string jsonFolderName;
    Index_Handler theIndex;
    Query_Processor queryProcessor;
    json_article *artPtr;

public:
    SuperSearch(std::string);
    ~SuperSearch();
    void startUI();
    void buildDataBaseJSON();
    void performQuery();
};

SuperSearch::SuperSearch(std::string folder)
    : jsonFolderName{folder}, theIndex{}, queryProcessor{theIndex.accessIndex(), theIndex.getDocs()}
{
}

SuperSearch::~SuperSearch()
{
}

void SuperSearch::startUI()
{
    system("clear");
    std::cout << "// Welcome to Moogle - the premier destination for your JSON searching needs"
              << "\n // Designed by Trae Gribble - Final Project: CS2341 - Spring 2024\n"
              << std::endl;
    while (true)
    {
        int choice;
        std::cout << "enter a number: " << std::endl;
        std::cout << "1. Build Index from JSON files" << std::endl;
        std::cout << "2. Build Index from disk" << std::endl;
        std::cout << "3. Start a search" << std::endl;
        std::cout << "4. I'm feeling lucky" << std::endl;
        std::cout << "5. Save Index to disk" << std::endl;
        std::cout << "6. print statistics" << std::endl;
        std::cout << "7. clear data" << std::endl;
        std::cout << "8. end program" << std::endl;

        std::cin >> choice;
        std::cout << std::endl;

        switch (choice)
        {
        case 1:
            buildDataBaseJSON(); // build index from JSON files
            break;

        case 2:
            std::cout << "Not implememnted" << std::endl; // build index from disk
            break;

        case 3:
            performQuery(); // start search
            break;

        case 4:
            std::cout << "Not implememnted" << std::endl; // perform random search
            break;

        case 5:
            std::cout << "Not implememnted" << std::endl; // save index to disk
            break;

        case 6:
            std::cout << "Not implememnted" << std::endl; // print statistics
            break;

        case 7:
            return; // clears data
            break;

        case 8:
            return; // exit
            break;
        }
    }
}

void SuperSearch::buildDataBaseJSON()
{
    
    system("clear");
    std::cout << "Building Database" << std::endl;
    std::chrono::duration<double> time;
    auto start = std::chrono::high_resolution_clock::now();
    theIndex.buildIndex(jsonFolderName); // build index from json
    auto end = std::chrono::high_resolution_clock::now();
    time = end - start;
    std::cout << "Database complete (Time: " << time.count() << " seconds)\nEnjoy moogling!\n" << std::endl;
}

void SuperSearch::performQuery()
{
    while(true)
    {
        system("clear");
        std::cout << "Moogling service:" << std::endl;
        std::cout << "You may enter \"ORG:<word>\" or \"PEOPLE:<word>\" to search for specefic categories" << std::endl;
        std::cout << "You may also type anything else you like and see what we can find. Let's get moogling!" << std::endl;
        std::cout << "\nPlease enter your search or -1 to return to main menu: ";
        std::string query;

        std::cin >> query;
        system("clear");
        if (query == "-1")
        {
            return;
        }

        std::cout << "Processing query" << std::endl;

        std::chrono::duration<double> time;
        auto start = std::chrono::high_resolution_clock::now();
        queryProcessor.processQuery(query);
        vector<std::pair<json_article, size_t>> result = queryProcessor.searchResults();
        auto end = std::chrono::high_resolution_clock::now();
        time = end - start;
        std::cout << "Query complete.\n"
                  << result.size() << " results found in " << time.count() << " seconds\n" << std::endl;

        std::cout << "Displaying top 15 results: " << std::endl;
        int i = 1;
        for (const auto &top : result)
        {
            std::cout << i << ". \"" << top.first.title << " by " << top.first.author << std::endl;
            if (i > 15)
                break;
        }
        cout << std::endl;

        bool check = true;
        while (check)
        {
            cout << "what else can I help you with?" << std::endl
                 << "1. View article\n"
                 << "2. Perform another search\n"
                 << "3. Return to main menu\n"
                 << "Please enter a number: ";

            int choice;
            std::cin >> choice;
            system("clear");
            switch (choice)
            {
            case 1:
                std::cout << "not implemented" << std::endl; // print article
                    break;

            case 2:
            check = false;
                break;

            case 3:
                return;
                break;
            }
        }
    }
}

#endif