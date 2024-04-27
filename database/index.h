// has avl orgs, avl people, avl words

/*The Index
The inverted file index (see http://en.wikipedia.org/wiki/Inverted_index) is a data structure that relates each
unique term from the corpus to the document(s) in which it appears. It allows for efficient execution of a query to
quickly determine in which documents a particular query term appears. For instance, let's assume we have the
following documents with ascribed contents:
• doc d1 = Computer network security
• doc d2 = network cryptography
• doc d3 = database security
The inverted file index for these documents would contain, at a very minimum, the following:
• computer = d1
• network = d1, d2
• security = d1, d3
• cryptography = d2
• database = d3
The query “computer security” would find the intersection of the documents that contained computer and the
documents that contained security.
• set of documents containing computer = d1
• set of documents containing security = d1, d3
• the intersection of the set of documents containing computer AND security = d1
In addition, you probably need to efficiently match document IDs like d1 to actual file names.
Inverted File Index Implementation Details
The heart of this project is the inverted file index. The goal is to efficiently find terms in the indices.
 To index the text of the articles, you will create an inverted index with an AVL tree. Each node of the tree
would represent a word being indexed and would provide information about all the articles that contain
said word using an appropriate data structure.
 To index organizations and persons, you will use separate instances of an AVL tree.
 Your implementation of AVL Tree will be a version that has a key (the term) and values (the documents)
and will operate like a map (see https://en.cppreference.com/w/cpp/container/map). Note that your values
can be a list of documents.
In other words, you’ll have 3 AVL Trees: one for the main index of words, one for organizations, and lastly, one for
persons.*/

#ifndef INDEX_H
#define INDEX_H

#include "../tree/avl_tree.h"

struct Index
{
    AvlTree<std::string, std::string> orgs;
    AvlTree<std::string, std::string> people;
    AvlTree<std::string, std::string> words;

    //calls word tree to build index from disk returns word count
    size_t buildFromDisk(std::string fileName)
    {
        return words.loadFromDisk(fileName);
    }
};

#endif