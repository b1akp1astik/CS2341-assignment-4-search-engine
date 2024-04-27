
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
#include "../utils/utils.h"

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

SuperSearch::SuperSearch(std::string s1)
    : command{s1}, args{""}, jsonFolderName{""}, theIndex{}, queryProcessor{theIndex.accessIndex(), theIndex.getDocs()}, ui{false}
{
    if(s1 == "ui"){
        startUI();
    }
    else{
        jsonFolderName = s1;
    }
}

SuperSearch::SuperSearch(std::string s1, std::string s2)
    : command{s1}, args{s2}, jsonFolderName{""}, theIndex{}, queryProcessor{theIndex.accessIndex(), theIndex.getDocs()}, ui{false}
{
    if(s1 == "index"){
        jsonFolderName = s2;
        buildDataBaseJSON();
        saveIndexToDisk();
    }
    else if(s1=="query"){
        buildIndexFromDisk();
        performQuery(s2);
    }
    else if(s1 == "ui"){
        jsonFolderName = s2;
        startUI();
    }
}

SuperSearch::~SuperSearch()
{
}

void SuperSearch::startUI()
{
    ui = true;
    startTime = std::chrono::high_resolution_clock::now();
    system("clear");
    std::cout << "// Welcome to Moogle - the premier destination for your JSON searching needs"
              << "\n // Designed by Trae Gribble - Final Project: CS2341 - Spring 2024\n"
              << std::endl;
    do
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

        if (!(std::cin >> choice))
        {
            system("clear");
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Please enter a number.\n"
                      << std::endl;
            continue;
        }
        std::cout << std::endl;

        switch (choice)
        {
        case 1:
            buildDataBaseJSON(); // build index from JSON files
            break;

        case 2:
            buildIndexFromDisk(); // build index from disk
            break;

        case 3:
            performQuery(""); // start search
            break;

        case 4:
            feelinLucky(); // perform random search
            break;

        case 5:
            saveIndexToDisk(); // save index to disk
            break;

        case 6:
            printStats(); // print statistics
            break;

        case 7:
            clearData(); // clears data
            break;

        case 8:
            system("clear");
            return; // exit
            break;
        }
    } while (true);
}

void SuperSearch::buildDataBaseJSON()
{
    if (!(std::filesystem::exists(jsonFolderName)))
    {
        cout << "Directory \"" << jsonFolderName << "\" not found!\n"
             << endl;
        return;
    }
    system("clear");
    std::cout << "Building Database from location: " << jsonFolderName << std::endl;
    std::chrono::duration<double> time;
    auto start = std::chrono::high_resolution_clock::now();
    theIndex.buildIndex(jsonFolderName); // build index from json
    auto end = std::chrono::high_resolution_clock::now();
    time = end - start;
    std::cout << "Database complete (Time: " << time.count() << " seconds)\nEnjoy moogling!\n"
              << std::endl;
}

void SuperSearch::performQuery(std::string cliQuery)
{
    if (theIndex.accessIndex().words.isEmpty())
    {
        std::cout << "You haven't built an index yet!\n"
                  << std::endl;
        return;
    }
    std::string query;
    while (true)
    {
        system("clear");
        std::cout << "Moogling service:" << std::endl;
        if(ui){
        std::cout << "You may enter \"ORG:<word>\" or \"PEOPLE:<word>\" to search for specefic categories (use \"_\" instead of spaces in titles)" << std::endl;
        std::cout << "You may also type anything else you like and see what we can find. Let's get moogling!" << std::endl;
        std::cout << "\nPlease enter your search or -1 to return to main menu: ";

        std::cin.ignore();
        std::getline(cin, query);
        system("clear");
        if (query == "-1")
        {
            system("clear");
            return;
        }
        }else{query = cliQuery;}

        std::cout << "Processing query" << std::endl;

        std::chrono::duration<double> time;
        auto start = std::chrono::high_resolution_clock::now();
        queryProcessor.processQuery(query);
        vector<std::pair<json_article, double>> result = queryProcessor.searchResults();
        auto end = std::chrono::high_resolution_clock::now();
        time = end - start;
        std::cout << "Query complete.\n"
                  << result.size() << " results found in " << time.count() << " seconds\n"
                  << std::endl;
        searchs++;
        std::cout << "Displaying top 15 results: " << std::endl;
        int i = 1;
        for (const auto &top : result)
        {
            std::cout << i << ". \"" << top.first.title << " by " << top.first.author << std::endl;
            i++;
            if (i > 15)
                break;
        }
        cout << std::endl;
        if(!ui){return;}
        bool check = true;
        while (check)
        {
            cout << "what else can I help you with?" << std::endl
                 << "1. View article\n"
                 << "2. Perform another search\n"
                 << "3. Return to main menu\n"
                 << "Please enter a number: ";

            int choice;
            if (!(std::cin >> choice))
            {
                system("clear");
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cerr << "Please enter a number.\n"
                          << std::endl;
                continue;
            }
            switch (choice)
            {
            case 1:
            {
                do
                {
                    system("clear");
                    std::cout << "Which document would you like to view?\n";
                    std::cout << "Displaying top 15 results: " << std::endl;
                    int i = 1;
                    for (const auto &top : result)
                    {
                        std::cout << i << ". \"" << top.first.title << " by " << top.first.author << std::endl;
                        i++;
                        if (i > 15)
                            break;
                    }
                    cout << std::endl;
                    std::cout << "Please enter number of the document or -1 to go back: " << std::endl;
                    if (!(std::cin >> choice))
                    {
                        system("clear");
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Please enter a number.\n"
                                  << std::endl;
                        continue;
                    }
                    if (choice == -1)
                    {
                        break;
                    }
                    if (choice <= 0 || choice - 1 >= result.size())
                    {
                        continue;
                    }
                    theIndex.printDoc(result.at(choice - 1).first.id); // print article
                    reads++;
                    break;

                } while (true);
            }
            break;

            case 2:
                check = false;
                break;

            case 3:
                system("clear");
                return;
                break;
            }
        }
    }
}

void SuperSearch::saveIndexToDisk()
{
    if(ui){system("clear");}
    if (theIndex.accessIndex().words.isEmpty())
    {
        std::cout << "You haven't built an index yet!\n"
                  << std::endl;
        return;
    }
    std::string indexFile = "./index.txt";
    std::string docsFile = "./docs.txt";

    std::cout << "Writing Index to disk in locations " << indexFile << " and " << docsFile << "." << std::endl;

    std::chrono::duration<double> time;
    auto start = std::chrono::high_resolution_clock::now();

    theIndex.saveToDisk(indexFile, docsFile);

    auto end = std::chrono::high_resolution_clock::now();
    time = end - start;
    std::cout << "Caching completed in " << time.count() << " seconds\n"
              << std::endl;
}

void SuperSearch::buildIndexFromDisk()
{
    system("clear");
    if (!(std::filesystem::exists("./index.txt") && std::filesystem::exists("./docs.txt")))
    {
        cout << "database is not present on disk!\n"
             << endl;
        return;
    }
    std::cout << "Building database from disk." << std::endl;

    std::chrono::duration<double> time;
    auto start = std::chrono::high_resolution_clock::now();

    theIndex.buildFromDisk("./index.txt", "./docs.txt");

    auto end = std::chrono::high_resolution_clock::now();
    time = end - start;
    std::cout << "Database complete (Time: " << time.count() << " seconds)\nEnjoy moogling!\n"
              << std::endl;
}

void SuperSearch::clearData()
{
    system("clear");
    bool check = true;
    do
    {
        std::cout << "Welcome to the delete menu\nPlease choose an option:" << std::endl;
        std::cout << "1. Clear Index\n";
        std::cout << "2. Delete cached index\n";
        std::cout << "3. Return to main menu" << std::endl;

        int choice;
        if (!(std::cin >> choice))
        {
            system("clear");
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Please enter a number.\n"
                      << std::endl;
            continue;
        }
        system("clear");
        switch (choice)
        {
        case 1:
        { // empty trees

            do
            {
                system("clear");
                if (theIndex.accessIndex().words.isEmpty())
                {
                    std::cout << "You haven't built an index yet!\n"
                              << std::endl;
                    return;
                }
                std::cout << "Are you sure you want to empty the current index?\n";
                std::cout << "Press 1 to confirm or 2 to return to previous menu.\n";

                if (!(std::cin >> choice))
                {
                    system("clear");
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cerr << "Please enter a number.\n"
                              << std::endl;
                    continue;
                }
                if (choice == 1)
                {
                    theIndex.clearIndex();
                    system("clear");
                    std::cout << "Index successfully cleared\n"
                              << std::endl;
                    break;
                }
                else if (choice == 2)
                {
                    break;
                }

            } while (true);
        } // emptys trees
        break;

        case 2:
        { // delete cached index

            do
            {
                system("clear");
                if (!(std::filesystem::exists("./index.txt") && std::filesystem::exists("./docs.txt")))
                {
                    cout << "database is not present on disk!\n"
                         << endl;
                    return;
                }
                std::cout << "Are you sure you want to delete the cached index?\n";
                std::cout << "This action is permanent\n";
                std::cout << "Press 1 to confirm or 2 to return to previous menu.\n";

                if (!(std::cin >> choice))
                {
                    system("clear");
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cerr << "Please enter a number.\n"
                              << std::endl;
                    continue;
                }
                if (choice == 1)
                {
                    const char *indexfile = "./index.txt";
                    const char *docsfile = "./docs.txt";

                    // Attempt to delete the file
                    if (std::remove(indexfile) != 0)
                    {
                        std::cout << "Error deleting \"./index.txt\"\n"
                                  << std::endl;
                    }
                    else
                    {
                        std::cout << "\"./index.txt\" successfully deleted\n"
                                  << std::endl;
                    }
                    if (std::remove(docsfile) != 0)
                    {
                        std::cout << "Error deleting \"./docs.txt\"\n"
                                  << std::endl;
                    }
                    else
                    {
                        std::cout << "\"./docs.txt\" successfully deleted\n"
                                  << std::endl;
                    }
                    break;
                }
                else if (choice == 2)
                {
                    break;
                }

            } while (true);
        } // delete cached index
        break;

        case 3:
            system("clear");
            return;
            break;
        }

    } while (check);
}

void SuperSearch::feelinLucky()
{
    system("clear");
    if (theIndex.accessIndex().words.isEmpty())
    {
        std::cout << "You haven't built an index yet!\n"
                  << std::endl;
        return;
    }

    json_article random = queryProcessor.randomArticle();
    luckys++;
    do
    {
        std::cout << "I found this for you!\n"
                  << ". \"" << random.title << " by " << random.author << std::endl;
        std::cout << "Would you like to view it or try again?" << std::endl;
        std::cout << "1. View article\n"
                  << "2. Try your luck again\n"
                  << "3. Return to main menu\n"
                  << "Please enter a number: ";

        int choice;
        if (!(std::cin >> choice))
        {
            system("clear");
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Please enter a number.\n"
                      << std::endl;
            continue;
        }
        system("clear");
        switch (choice)
        {
        case 1:
        {
            while (true)
            {
                std::string s;
                theIndex.printDoc(random.id);
                reads++;
                std::cout << "Press 1 to continue or 2 for main menu: ";
                std::cin >> s;
                if (s == "1")
                {
                    break;
                }
                else if (s == "2")
                {
                    system("clear");
                    return;
                }
            }
        }
        break;

        case 2:
            random = queryProcessor.randomArticle();
            luckys++;
            break;

        case 3:
            return;
            break;
        }
    } while (true);
}

void SuperSearch::printStats()
{

    system("clear");
    if (theIndex.accessIndex().words.isEmpty())
    {
        std::cout << "You haven't built an index yet!\n"
                  << std::endl;
        return;
    }
    do
    {
        std::chrono::duration<double> time;
        auto end = std::chrono::high_resolution_clock::now();
        time = end - startTime;
        system("clear");
        std::cout << "// This is where the numbers are." << std::endl;
        std::cout << theIndex.getDocs().size() << " files have been processed into:\n"
                  << theIndex.wordCount() << " words\n"
                  << theIndex.personCount() << " people\n"
                  << theIndex.orgCount() << " organizations\n"
                  << "This session has been running for " << time.count() << " seconds\n"
                  << "You have performed " << searchs << " searches\n"
                  << "You got lucky " << luckys << " times\n"
                  << std::endl;
        std::cout << "Press 1 to return to main menu." << std::endl;
        std::cout << "Or press 2 to view the top entries in the database" << std::endl;
        std::string s;
        std::cin >> s;

        if (s == "1")
        {
            return;
        }
        else if (s == "2")
        {
            system("clear");
            std::cout << "Welcome to the leaderboards!" << std::endl;
            std::cout << "1. Top Words\n"
                      << "2. Top People\n"
                      << "3. Top Organizations\n"
                      << "4. Return to previous menu\n"
                      << "Please enter a number:" << std::endl;

            int choice;
            if (!(std::cin >> choice))
            {
                system("clear");
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cerr << "Please enter a number.\n"
                          << std::endl;
                continue;
            }
            system("clear");
            switch (choice)
            {
            case 1:
            {
                do
                {
                    std::cout << "// Top Words:\n"
                              << "How many results would you like? or enter -1 to return: ";
                    int results;
                    if (!(std::cin >> results))
                    {
                        system("clear");
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cerr << "Please enter a number.\n"
                                  << std::endl;
                        continue;
                    }
                    if (results == -1)
                    {
                        break;
                    }
                    system("clear");
                    std::vector<std::pair<std::string, size_t>> top = theIndex.topWords(results);
                    std::cout << "// Top Words:" << std::endl;
                    int i = 1;
                    for (const auto &pair : top)
                    {
                        std::cout << i << ". " << pair.first << " with " << pair.second << " entries." << std::endl;
                        i++;
                    }

                } while (true);
            }

                system("clear");
                break;

            case 2:
            {
                do
                {
                    std::cout << "// Top People:\n"
                              << "How many results would you like? or enter -1 to return: ";
                    int results;
                    if (!(std::cin >> results))
                    {
                        system("clear");
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cerr << "Please enter a number.\n"
                                  << std::endl;
                        continue;
                    }
                    if (results == -1)
                    {
                        break;
                    }
                    system("clear");
                    std::vector<std::pair<std::string, size_t>> top = theIndex.topPeople(results);
                    std::cout << "// Top People:" << std::endl;
                    int i = 1;
                    for (const auto &pair : top)
                    {
                        std::cout << i << ". " << pair.first << " with " << pair.second << " entries." << std::endl;
                        i++;
                    }

                } while (true);
            }
                system("clear");
                break;

            case 3:
            {
                do
                {
                    std::cout << "// Top Organizations:\n"
                              << "How many results would you like? or enter -1 to return: ";
                    int results;
                    if (!(std::cin >> results))
                    {
                        system("clear");
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cerr << "Please enter a number.\n"
                                  << std::endl;
                        continue;
                    }
                    if (results == -1)
                    {
                        break;
                    }
                    system("clear");
                    std::vector<std::pair<std::string, size_t>> top = theIndex.topOrgs(results);
                    std::cout << "// Top Organizations:" << std::endl;
                    int i = 1;
                    for (const auto &pair : top)
                    {
                        std::cout << i << ". " << pair.first << " with " << pair.second << " entries." << std::endl;
                        i++;
                    }

                } while (true);
            }
                system("clear");
                break;

            case 4:
                system("clear");
                return;
                break;
            }
        }
    } while (true);
}

#endif