#include <iostream>

#include "catch2/catch_tests.h"
#include "search_engine/SuperSearch.h"

using namespace std;

int main(int argc, char **argv)
{
    if(argc == 1){
        CatchTests();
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
    cout << "Usage:\n"
         << "\tIndex all files in <directory> and store the index in one or several files:\n"
         << "\tsupersearch index <directory>\n\n"
         << "\tLoad the existing index and perform the following query:\n"
         << "\tsupersearch query \"social network PERSON:cramer\"\n\n"
         << "\tStart a simple text-based user interface that lets the user create an index,\n\tsave/load the index and perform multiple queries:\n"
         << "\tsupersearch ui\n\n";

    

    cout << "supersearch not implemented yet." << endl; 
    }
    return 0;
}