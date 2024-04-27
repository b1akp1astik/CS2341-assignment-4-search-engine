#include <iostream>

#include "catch2/catch_tests.h"
#include "search_engine/SuperSearch.h"

using namespace std;

int main(int argc, char **argv)
{
    if(argc == 1){
        return 0;
    }
    if(argc == 2){
    SuperSearch search(argv[1]);
    }
    else if(argc == 3){
    SuperSearch search(argv[1], argv[2]);
    }
    else{
    cout << argv[1] << "has too many args!";
    }
    return 0;
}