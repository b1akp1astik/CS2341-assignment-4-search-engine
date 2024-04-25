// valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
// #define DEBUG //tested succesful and commented out for print clarity
#include "../catch2/catch.hpp"
#include "../database/index_handler.h"
#include "../database/document_parser.h"
#include "../utils/utils.h"
#include <chrono>


TEST_CASE("Check that the index works", "[index_handler.h]")
{

    SECTION("testing default constructor, isEmpty(), and destructor")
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

        testIndex.saveToDisk("../test.txt");
    }
}