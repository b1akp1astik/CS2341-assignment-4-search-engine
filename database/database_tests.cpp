// valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
#include "../catch2/catch.hpp"
#include "../database/index_handler.h"
#include "../database/document_parser.h"
#include "../utils/utils.h"
#include <chrono>
#include <filesystem>


TEST_CASE("Check that the index works", "[index_handler.h]")
{

    SECTION("testing default constructor, buildIndex, printstats and destructor")
    {
        std::chrono::duration<double> time;
        auto start = std::chrono::high_resolution_clock::now();

        Index_Handler testIndex;
        testIndex.printStats();
        testIndex.buildIndex("../sample_data");

        auto end = std::chrono::high_resolution_clock::now();
        time = end - start;
        std::cout << "Index Complete (this took " << time.count() * 1000 << " milliseconds)\n";
        testIndex.printStats();
    }

    SECTION("testing accessindex and getdocs"){
        Index_Handler testIndex;
        Index* i = &testIndex.accessIndex();
        std::unordered_map<std::string, json_article>* d = &testIndex.getDocs();
        REQUIRE(i != nullptr);
        REQUIRE(d != nullptr);
        REQUIRE_FALSE(i->words.contains("x"));
        REQUIRE(d->empty());
    }

    SECTION("Testing saveToDisk, buildFromDisk, clearIndex, printDoc;"){
        Index_Handler testIndex;
        testIndex.buildIndex("../sample_data");
        testIndex.saveToDisk("../catch2/TestFolder/test1.txt", "../catch2/TestFolder/test2.txt");
        REQUIRE(std::filesystem::exists("../catch2/TestFolder/test1.txt"));
        REQUIRE(std::filesystem::exists("../catch2/TestFolder/test2.txt"));
        Index* i = &testIndex.accessIndex();
        REQUIRE_FALSE(i->words.isEmpty());
        testIndex.clearIndex();
        REQUIRE(i->words.isEmpty());
        testIndex.buildFromDisk("../catch2/TestFolder/test1.txt", "../catch2/TestFolder/test2.txt");
        REQUIRE_FALSE(i->words.isEmpty());
        //testIndex.printDoc("e17252151a2d36344b7104d14805414a55042abe");
    }

    SECTION("testing wordCount(), orgCount(), personCount();"){
        Index_Handler i;
        i.buildFromDisk("../catch2/TestFolder/test1.txt", "../catch2/TestFolder/test2.txt");
        REQUIRE(i.orgCount() != 0);
        REQUIRE(i.wordCount() != 0);
        REQUIRE(i.personCount() != 0);
    }
}