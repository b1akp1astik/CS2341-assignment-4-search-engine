#include "index_handler.h"

Index_Handler::Index_Handler()
    : theDocParser{theIndex, wordCounts}, orgs{0}, people{0}, words{0}
{
}

Index_Handler::~Index_Handler()
{
}

void Index_Handler::buildIndex(std::string folderName)
{
    clearIndex();
    words = theDocParser.processDocuments(folderName);
    for (const auto &docs : theDocParser.getDocs())
    {
        for (const auto &orgs : docs.second.orgs)
        {
            std::string org = orgs;
            utils::cleanSpec(org);
            theIndex.orgs.insert(org, docs.first);
            this->orgs++;
            if (orgCounts.count(org) > 0)
            {
                orgCounts[org]++;
            }
            else
            {
                orgCounts[org] = 1;
            }
        }
        for (const auto &peop : docs.second.people)
        {
            std::string person = peop;
            utils::cleanSpec(person);
            theIndex.people.insert(person, docs.first);
            this->people++;
            if (peopleCounts.count(person) > 0)
            {
                peopleCounts[person]++;
            }
            else
            {
                peopleCounts[person] = 1;
            }
        }
    }
}

void Index_Handler::printStats()
{
    std::string stats = theDocParser.getStats();
    std::cout << stats << std::endl;
}

Index &Index_Handler::accessIndex()
{
    return theIndex;
}

Index_Handler::Documents &Index_Handler::getDocs()
{
    return theDocParser.getDocs();
}

void Index_Handler::saveToDisk(std::string treeFile, std::string docsFile)
{
    theIndex.words.saveToDisk(treeFile);
    theDocParser.saveDocsToDisk(docsFile);
}

void Index_Handler::buildFromDisk(std::string treeFile, std::string docsFile)
{
    clearIndex();
    theDocParser.loadDocsFromDisk(docsFile);
    words = theIndex.buildFromDisk(treeFile);
    wordCounts = theIndex.words.getWordMap();

    for (const auto &docs : theDocParser.getDocs())
    {
        for (const auto &orgs : docs.second.orgs)
        {
            std::string org = orgs;
            utils::cleanSpec(org);
            theIndex.orgs.insert(org, docs.first);
            this->orgs++;
            if (orgCounts.count(org) > 0)
            {
                orgCounts[org]++;
            }
            else
            {
                orgCounts[org] = 1;
            }
        }
        for (const auto &peop : docs.second.people)
        {
            std::string person = peop;
            utils::cleanSpec(person);
            theIndex.people.insert(person, docs.first);
            this->people++;
            if (peopleCounts.count(person) > 0)
            {
                peopleCounts[person]++;
            }
            else
            {
                peopleCounts[person] = 1;
            }
        }
    }
}

void Index_Handler::clearIndex()
{
    words = 0;
    people = 0;
    orgs = 0;
    wordCounts.clear();
    peopleCounts.clear();
    orgCounts.clear();
    theIndex.words.makeEmpty();
    theIndex.orgs.makeEmpty();
    theIndex.people.makeEmpty();
}

void Index_Handler::printDoc(std::string uuid)
{
    theDocParser.printDoc(uuid);
}

size_t Index_Handler::wordCount()
{
    return words;
}
size_t Index_Handler::orgCount()
{
    return orgs;
}
size_t Index_Handler::personCount()
{
    return people;
}

std::vector<std::pair<std::string, size_t>> Index_Handler::topWords(int x)
{
    std::vector<std::pair<std::string, size_t>> topFive;
    std::copy(wordCounts.begin(), wordCounts.end(), std::back_inserter(topFive));
    std::sort(topFive.begin(), topFive.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
    topFive.resize(x);
    return topFive;
}

std::vector<std::pair<std::string, size_t>> Index_Handler::topOrgs(int x)
{
    std::vector<std::pair<std::string, size_t>> topFive;
    std::copy(orgCounts.begin(), orgCounts.end(), std::back_inserter(topFive));
    std::sort(topFive.begin(), topFive.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
    topFive.resize(x);
    return topFive;
}

std::vector<std::pair<std::string, size_t>> Index_Handler::topPeople(int x)
{
    std::vector<std::pair<std::string, size_t>> topFive;
    std::copy(peopleCounts.begin(), peopleCounts.end(), std::back_inserter(topFive));
    std::sort(topFive.begin(), topFive.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
    topFive.resize(x);
    return topFive;
}