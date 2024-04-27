// valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
// #define DEBUG //tested succesful and commented out for print clarity
#include "../catch2/catch.hpp"
#include "../tree/avl_tree.h"

TEST_CASE("Check that the Map works", "[avl_tree.h]")
{

    SECTION("testing default constructor, isEmpty(), and destructor")
    {
        AvlTree<int, int> testTree;
        REQUIRE(testTree.isEmpty());
        testTree.insert(5, 8);
        REQUIRE(testTree.contains(5));
        REQUIRE(testTree[5].count(8) > 0);
    }

    SECTION("testing isEmpty()")
    {
        AvlTree<int, int> testTree;
        REQUIRE(testTree.isEmpty());
        testTree.insert(5, 3);
        REQUIRE_FALSE(testTree.isEmpty());
    }

    SECTION("tesing insert and contains function")
    {
        AvlTree<int, std::string> testTree;
        REQUIRE_FALSE(testTree.contains(5));
        testTree.insert(5, "yes");
        REQUIRE(testTree.contains(5));
        testTree.insert(1, "no");
        REQUIRE(testTree.contains(1));
        REQUIRE(testTree.contains(5));
        for (size_t i = 0; i < 10; i++)
        {
            testTree.insert(i, "");
        }
        for (size_t i = 0; i < 10; i++)
        {
            REQUIRE(testTree.contains(i));
        }
        REQUIRE_FALSE(testTree.contains(10));
    }

    SECTION("testing operator[]() function")
    {
        AvlTree<int, std::string> testTree;
        testTree.insert(1, "yes");
        testTree.insert(2, "no");
        testTree.insert(3, "maybe");
        testTree.insert(4, "so");
        testTree.insert(5, "wow");
        REQUIRE(testTree[3].count("maybe") > 0);
        REQUIRE(testTree[5].count("wow") > 0);
        REQUIRE(testTree[1].count("yes") > 0);
        REQUIRE(testTree[2].count("no") > 0);
        REQUIRE(testTree[4].count("so") > 0);
        testTree[6].insert({"nice",1});
        REQUIRE(testTree.contains(6));
        REQUIRE(testTree[6].count("nice") > 0);
        REQUIRE_FALSE(testTree[1].count("no") > 0);
        REQUIRE(testTree[8].count("") > 0);
    }

    SECTION("testing copy constructor and isEmpty() with empty tree")
    {
        AvlTree<int, std::string> testTree;
        AvlTree<int, std::string> copyTree(testTree);
        REQUIRE(testTree.isEmpty());
        REQUIRE(copyTree.isEmpty());
    }

    SECTION("testing copy constructor with populated tree")
    {
        AvlTree<int, std::string> testTree;
        testTree.insert(1, "yes");
        testTree.insert(2, "no");
        testTree.insert(3, "maybe");
        testTree.insert(4, "so");
        testTree.insert(5, "wow");
        AvlTree<int, std::string> copyTree(testTree);
        REQUIRE(copyTree.contains(1));
        REQUIRE(copyTree.contains(2));
        REQUIRE(copyTree.contains(3));
        REQUIRE(copyTree.contains(4));
        REQUIRE(copyTree.contains(5));
        REQUIRE(copyTree[3].count("maybe") > 0);
        REQUIRE(copyTree[5].count("wow") > 0);
        REQUIRE(copyTree[1].count("yes") > 0);
        REQUIRE_FALSE(testTree.isEmpty());
        REQUIRE_FALSE(copyTree.isEmpty());
    }

    SECTION("testing operator= function")
    {
        AvlTree<int, std::string> testTree;
        testTree.insert(1, "yes");
        testTree.insert(2, "no");
        testTree.insert(3, "maybe");
        testTree.insert(4, "so");
        testTree.insert(5, "wow");
        AvlTree<int, std::string> equalTree = testTree;
        REQUIRE(equalTree.contains(1));
        REQUIRE(equalTree.contains(2));
        REQUIRE(equalTree.contains(3));
        REQUIRE(equalTree.contains(4));
        REQUIRE(equalTree.contains(5));
        REQUIRE(equalTree[3].count("maybe") > 0);
        REQUIRE(equalTree[5].count("wow") > 0);
        REQUIRE(equalTree[1].count("yes") > 0);
        REQUIRE_FALSE(testTree.isEmpty());
        REQUIRE_FALSE(equalTree.isEmpty());
    }

    SECTION("testing find() function")
    {
        AvlTree<int, std::string> testTree;
        testTree.insert(1, "yes");
        testTree.insert(2, "no");
        testTree.insert(3, "maybe");
        testTree.insert(4, "so");
        testTree.insert(5, "wow");
        REQUIRE(testTree.find(1).values.count("yes") > 0);
        REQUIRE(testTree.find(2).values.count("no") > 0);
        REQUIRE(testTree.find(3).values.count("maybe") > 0);
        REQUIRE(testTree.find(4).values.count("so") > 0);
        REQUIRE(testTree.find(5).values.count("wow") > 0);
    }

    SECTION("Testing insert with duplicate values"){
        AvlTree<int, int> testTree;
        testTree.insert(1,1);
        testTree.insert(1,2);
        testTree.insert(1,3);
        testTree.insert(1,4);
        REQUIRE(testTree[1].size() == 4);
    }

    SECTION("testing makeEmpty() function")
    {
        AvlTree<int, std::string> testTree;
        REQUIRE(testTree.isEmpty());
        testTree.insert(1, "yes");
        testTree.insert(2, "no");
        testTree.insert(3, "maybe");
        testTree.insert(4, "so");
        testTree.insert(5, "wow");
        REQUIRE_FALSE(testTree.isEmpty());
        testTree.makeEmpty();
        REQUIRE(testTree.isEmpty());
    }

    SECTION("testing remove() function")
    {
        AvlTree<int, std::string> testTree;
        REQUIRE(testTree.isEmpty());
        testTree.insert(1, "yes");
        testTree.insert(2, "no");
        testTree.insert(3, "maybe");
        testTree.insert(4, "so");
        testTree.insert(5, "wow");
        REQUIRE_FALSE(testTree.isEmpty());
        REQUIRE(testTree.contains(2));
        testTree.remove(2);
        REQUIRE_FALSE(testTree.contains(2));
        REQUIRE(testTree.contains(1));
        testTree.remove(1);
        REQUIRE_FALSE(testTree.contains(1));
        REQUIRE(testTree.contains(3));
        testTree.remove(3);
        REQUIRE_FALSE(testTree.contains(3));
        REQUIRE(testTree.contains(4));
        testTree.remove(4);
        REQUIRE_FALSE(testTree.contains(4));
        REQUIRE(testTree.contains(5));
        testTree.remove(5);
        REQUIRE_FALSE(testTree.contains(5));
        REQUIRE(testTree.isEmpty());
    }

    SECTION("Testing balancing and prettyPrintTree() with random key insertion")
    {
        AvlTree<double, std::string> t;

        double data[] = {24.3, 22.0, 23.8, 17.7, 0.0};

        for (auto &d : data)
        {   
            int x = d;
            char y = 'a';
            y += x;
            std::string s = "";
            s += y;
            s+=y;
            t.insert(d, s);
            REQUIRE(t.find(d).height < 2);
        }

        cout << "Final tree" << endl;
        t.prettyPrintTree();

        AvlTree<int, int> testTree;

        for (int i = 0; i < 100; ++i)
        {
            int j = rand();
            testTree.insert(j, i);
            REQUIRE(testTree.find(j).height < 2);
        }
    } 

    SECTION("Testing Nested Map"){
        AvlTree<std::string, std::string> testTree;
        testTree.insert("yes", "123");
        testTree.insert("yes", "123");
        testTree.insert("yes", "456");
        REQUIRE(testTree["yes"]["123"] == 2);
        REQUIRE(testTree["yes"].size() == 2);
        testTree["hello"]["234"];
        REQUIRE(testTree["hello"]["234"] == 0);
        testTree["no"]["567"] = 5;
        REQUIRE(testTree["no"]["567"] == 5);

        testTree.prettyPrintTree();

    }

    SECTION("Testing Persistence"){
        AvlTree<std::string,std::string> testTree;
        testTree.insert("yes", "123");
        testTree.insert("yes", "123");
        testTree.insert("yes", "456");
        REQUIRE(testTree["yes"]["123"] == 2);
        testTree.saveToDisk("test.txt");
        testTree.makeEmpty();
        REQUIRE(testTree.isEmpty());
        testTree.loadFromDisk("test.txt");
        REQUIRE_FALSE(testTree.isEmpty());
        REQUIRE(testTree["yes"]["123"] == 2);
    }
}