## A first UML diagram. [3]

Add your UML class diagram here.

Replace the following image with your diagram. You can draw it by hand and take a photo.
![UML Class Diagram](UML_class.png)

## A description of what each class does and what data structures it uses. [3]

1. Index:

    > Index of search engine. Stores and manages an avl tree for orgs, people, and words. Contains function to search called via index handler via query processor.

2. Index Handler

    > Acts as the interfece between index and other pieces of search engine. Functions to create persistence will exist here allowing for serialization and deserialization. will contain document parser and index. interfaces with document parser to build the avl trees held in index. interfaces with query processor to search the index.

3. Porter2 Stemmer

    > Open source stemming class. Has functions to stem and trim. breaks down words into roots for clarity and ease of indexing/querying. Works with strings. will be used by the query processor and document parser.

4. Document Parser

    > contained in index handler. takes JSON files and populates the avl trees for the index. stems, trims, and uses stop words.

5. Query Processor

    > Processes user queries into search engine. Will break down words and args entered into search query to retrieve results. will exhibit logical AND, OR, as well as specefic retrieval of orgs, and people. will hold queries as string vectors and send them to the index handler for data retrieval.

6. AVL Tree

    > Data structure used to house index. 3 different trees will be implemented as maps containing words, orgs, and people. This will be the data struct the index uses.

7. User Interface

    > A command line interface for the user to input queries to retrieve data from the index. will be entirely string based interaction. will call supersearches functions based on input text.

8. Super Search

    > acts as the interface between all the classes. will be declared as an object in main containing the ui, query processor, and index handler. all functions will be activated via the ui where you can build index, save index, and perform searches.

9. Main

    > Where the program will be initiated from. will have super search object. program is initiated by starting super searches ui.


## A short description of how the classes interact with each other to create an index and perform a query. [2]

1. Description:

    > Program begins with main creating a super search object where the UI will be initiated. All functionality will begin with the UI. Through the UI the user will enter a command to build INDEX. the SuperSearches INDEX HANDLER will then interface with DOCUMENT PARSER to build the INDEX from the designated documents and folders. The text will be cleaned and parsed for organization via PORTER2 STEMMER and the user will have the ability to retain data through persistence. The INDEX itself will be held in AVL TREE maps which will be contained within the INDEX class. Once the INDEX is built the user will interface through the supersearches UI to input search queries via the supersearches QUERY PROCESSOR. Search queries will be cleaned and relayed to the INDEX via the INDEX HANDLER for data retrieval.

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