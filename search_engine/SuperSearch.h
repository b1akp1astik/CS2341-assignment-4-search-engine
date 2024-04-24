
#ifndef INDEX_HANDLER_H
#define INDEX_HANDLER_H

#include <string>
#include <iostream>

#include "../database/index_handler.h"

class SuperSearch
{
private:
    
public:
    SuperSearch(/* args */);
    ~SuperSearch();
    void startUI();
};

SuperSearch::SuperSearch(/* args */)
{
}

SuperSearch::~SuperSearch()
{
}

void SuperSearch::startUI(){
    std::cout << "// Welcome to Moogle - the premier destination for your JSON searching needs"
                << "\n // Designed by Trae Gribble - Final Project: CS2341 - Spring 2024\n" << std::endl;
    while(true){
        int choice = 10;
        
    }
}



#endif