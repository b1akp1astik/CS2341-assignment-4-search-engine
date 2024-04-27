## A first UML diagram. [3]

Add your UML class diagram here.

Replace the following image with your diagram. You can draw it by hand and take a photo.
![UML Class Diagram](UML_class.png)

## A description of what each class does and what data structures it uses. [3]

1. Index:

    > Index of search engine. Implemented as a struct containing an avl tree for orgs, people, and words. Tree is a binary search MultiMap with the values of each key stored as an unordered map holding document id's and the amount that word appeared in each doc. contains function to Build tree from a text file and save to a text file.

2. Index Handler

    > Acts as the interfece between index and other pieces of search engine. interfaces with document parser to build the avl trees held in index. Also interfaces with doc parser to build a map of the articles for reference in searches. the orgs and people trees are built via the data held in the docs as well. interfaces with query processor to search the index. Holds the index, and document parser as objects. maintains a count of total words, orgs, people, and the amount of articles for each. function to build index is held here. time complexity is o(d(o+p+w)), to iterate through docs and build each tree. functions to save and build from disk also exist here and various other helper functions.

3. Porter2 Stemmer

    > Open source stemming class. Has functions to stem and trim. breaks down words into roots for clarity and ease of indexing/querying. Works with strings. will be used by the query processor and document parser.

4. Document Parser

    > contained in index handler. takes JSON files and parses them into document structs held as a map of uuids to the various data like author and title. simultaneously builds word tree from the text present in each doc. it also stores variables to track statistics while it parses like word counts, people, orgs etc. accesses the index via a pointer. Holds function to process the json docs, a function to build the doc data map, and the ability to save and load the docs data to and from disk. is able to pass the docs data by reference and print the text of a document.

5. Query Processor

    > Processes user queries into search engine. Will break down words and args entered into search query to retrieve results. exhibita logical AND and not functionality in queries, as well as specefic retrieval of orgs, and people. accesses the documents map via a pointer. returns search result as a vector of the top 15 intersected matches. the top 15 is calculated by an term frequency inverse doc frequency. takes queries as a string and parses them into induvidual words to search the various maps according to the users entry. also has the ability to generate a random iterator to a point in the doc map for random searches.

6. AVL Tree

    > Data structure used to house index. 3 different trees implemented as maps containing words, orgs, and people. Tree's time complexities are O(logn). The tree was taken from class notes and adapted for use as a multimap with minimal changes. includes a find function of O(logn), the addition of the multimap implementation, a caching functionality, and an additional map variable storing the count of each unique word.

7. Super Search

    > acts as the interface between all the classes. will be declared as an object in main containing the query processor, and index handler. all functions will be activated via the ui where you can build index, save index, and perform searches. also has cli functionality for searches and indexing.

8. Main

    > Where the program will be initiated from. will have super search object. program is initiated by starting super searches ui. takes cli arguments.


## A short description of how the classes interact with each other to create an index and perform a query. [2]

1. Description:

    > Program begins with main creating a supersearch object where the UI will be initiated. All functionality will begin with the UI. Through the UI the user will enter a command to build INDEX. the SuperSearches INDEX HANDLER will then interface with DOCUMENT PARSER to build the INDEX from the designated documents and folders. The text will be cleaned and parsed for organization via PORTER2 STEMMER as well as a utility string cleaning UTILS.cpp. The documents are each saved as a map for future reference. Once the index is built the ui can initiate search queries via the query processor which breaks up the input string into words and special people org and not checks. if an org or person is found the query processor searches those trees in addition to the word tree. it then finds the intersection between the different words and orgs and returns the top 15 results based on a term frequency inverse doc frequency scaling. once the search is complete the ability to read any of the 15 documents is available or infinite additional searches. The INDEX itself will be held in AVL TREE maps which will be contained within the INDEX struct in the INDEX_HANDLER. Once the INDEX is built the user will interface through the supersearches UI to input search queries via the supersearches QUERY PROCESSOR. Search queries will be cleaned and relayed to the INDEX via the INDEX HANDLER for data retrieval. Once an index is built the user will also have the ability to save the index to disc as 2 .txt files. these can be read from to rebuild the index at faster speeds in the same session or at a later time.

## A timeline for implementing the different pieces with the projected completion date for each component. [2]

Weekly milestones/tasks. Set out a plan at the beginning and then record when you got it done.

| Task        | Planned completion | Actual completion |
| ----------- | :-----------------:| :---------------: |
|implement map            | Apr 9               | x     |
| test tree               | Apr 10              | x     |
|implement document parser| Apr 13              | x     |
|  build data base        | Apr 14              | x     |
|implement query processor| Apr 18              | x     |
|  implement ui           | Apr 19              | x     |
|  create persistence     | Apr 21              | x     |
|  clean code and test    | Apr 25              | x     |
|    write documentation  | Apr 26              | x     |