// implement iterator
#ifndef AVL_TREE_H
#define AVL_TREE_H

// #define DEBUG  // Debug macro, uncomment to enable debug mode

#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <fstream>
#include <cmath>

using namespace std;

/*
 * @class AvlTree
 * @brief This implementation is based on the unbalanced binary search tree and adds hight information
 * to the nodes and a balance function to perform the needed rotations.
 */
template <typename Comparable, typename Valuetype>
class AvlTree
{
    typedef std::unordered_map<Valuetype, double> Values;

private:
    struct AvlNode
    {
        Comparable key; // unique value for sorting and identification (in this csae it is the words/orgs/people)
        Values values;  // associated contents of key(a set of doc ID's that contain the keys)
        AvlNode *left;  // left child
        AvlNode *right; // right child
        int height;     // Height of the node used for balancing

        AvlNode(const Comparable &theKey, const Valuetype &theValue, AvlNode *lt, AvlNode *rt, int h)
            : key{theKey}, left{lt}, right{rt}, height{h}
        {
            values[theValue] = 1;
        }

        AvlNode(const Comparable &theKey, const Values &theValues, AvlNode *lt, AvlNode *rt, int h)
            : key{theKey}, values{theValues}, left{lt}, right{rt}, height{h}
        {
        }
    };

    AvlNode *root;
    unordered_map<std::string,size_t> wordCount;

    // Allowed imbalance in the AVL tree. A higher value will make balancing cheaper
    // but the search less efficient.
    static const int ALLOWED_IMBALANCE = 1;

public:
    // Default constructor
    AvlTree() : root{nullptr}
    {
    }

    // Rule-of-3 Part 1: Copy constructor
    AvlTree(const AvlTree &rhs) : root{nullptr}
    {
        root = clone(rhs.root);
    }

    // Rule-of-3 Part 2: Destructor
    ~AvlTree()
    {
        makeEmpty();
    }

    // Rule-of-3 Part 3: Copy assignment operator
    AvlTree &operator=(const AvlTree &rhs)
    {
        if (this != &rhs)
        {
            makeEmpty();
            root = clone(rhs.root);
        }

        return *this;
    }

    // Move semantics could be implemented here.

    /**
     * Returns true if x is found in the tree.
     */
    bool contains(const Comparable &x) const
    {
        return contains(x, root);
    }

    /// @brief searches tree for node containing passed key
    /// @param x is key of node to search for
    /// @return returns by reference the corresponding node
    AvlNode &find(const Comparable &x) const
    {
        return find(x, root);
    }

    /**
     * Test if the tree is logically empty.
     * Return true if empty, false otherwise.
     */
    bool isEmpty() const
    {
        return root == nullptr;
    }

    /**
     * Print the tree structure.
     */
    void prettyPrintTree() const
    {
        prettyPrintTree("", root, false);
    }

    /**
     * Make the tree empty.
     */
    void makeEmpty()
    {
        makeEmpty(root);
    }

    /**
     * Insert x into the tree; duplicates are ignored.
     */
    void insert(const Comparable &x, const Valuetype &y)
    {
        insert(x, y, root);
    }

    Values &operator[](const Comparable &key)
    {
        // if key is not present in tree, then it creates a new node, and returns the value at that node
        // if the key is present, then it just returns the already existing value at that node
        return bracketHelper(this->root, key);
    }

    /**
     * Remove x from the tree. Nothing is done if x is not found.
     */
    void remove(const Comparable &x)
    {
        remove(x, root);
    }

    void saveToDisk(std::string fileName)
    {

        std::ofstream out(fileName);
        if (!out.is_open())
        {
            std::cout << "Error: Unable to open file " << fileName << std::endl;
            return;
        }
        recursivePrintToFile(root, out);
        out.close();
    }

    size_t loadFromDisk(std::string fileName)
    {
        size_t words = 0;
        this->makeEmpty();
        std::ifstream in(fileName);
        if (!in.is_open())
        {
            std::cout << "Error: Unable to open file " << fileName << std::endl;
            return 0;
        }
        std::string line;
        while (std::getline(in, line))
        {
            std::istringstream iss(line);
            std::string word;
            iss >> word; // capture key
            std::string uuid;
            std::string dbl;
            wordCount[word] = 1;
            while (iss >> uuid >> dbl) //loop to capture all uuid's and scores
            {
                double score = std::stod(dbl);
                this->operator[](word)[uuid] = score;// insert node
                wordCount[word]++;
                words++;
            }
        }
        return words;
    }

    void setInverseDocFreq(double totalFiles)
    {
        setInverseDocFreq(root, totalFiles);
    }

    std::unordered_map<std::string, size_t> &getWordMap(){
        return wordCount;
    }

#ifdef DEBUG
    /**
     * Check if the tree is balanced and that the height of the nodes is correct.
     * Throws an exception if the tree is not balanced or the height is wrong.
     * This function is not necessary in production code since the tree is always balanced.
     * It is only compiled when DEBUG is defined.
     */

    int check_balance()
    {
        return check_balance(root);
    }
#endif

private:
    /**
     * Internal method to insert into a subtree.
     * x is the item to insert.
     * t is the node that roots the subtree.
     * Set the new root of the subtree.
     */
    void insert(const Comparable &x, const Valuetype &y, AvlNode *&t)
    {
        if (t == nullptr)
        {

            t = new AvlNode{x, y, nullptr, nullptr, 0};
            return; // a single node is always balanced
        }

        if (x < t->key)
            insert(x, y, t->left);
        else if (t->key < x)
            insert(x, y, t->right);
        else
        {
            auto it = t->values.find(y);
            if (it != t->values.end())
            {
                t->values[y]++;
            }
            else
            {
                t->values[y] = 1;
                return;
            }
        }

        // This will call balance on the way back up the tree. It will only balance
        // once at node the where the tree got imbalanced (called node alpha in the textbook)
        // and update the height all the way back up the tree.
        balance(t);
    }

    void setInverseDocFreq(AvlNode *&t, double totalFiles)
    {
        if (t == nullptr)
        {
            return;
        }
        double invDocFreq = log10(totalFiles / double(t->values.size()));
        for (const auto &pair : t->values)
        {
            t->values[pair.first] *= invDocFreq;
        }
        setInverseDocFreq(t->left, totalFiles);
        setInverseDocFreq(t->right, totalFiles);
    }


    void recursivePrintToFile(AvlNode *&t, std::ofstream &out)
    {
        if (t == nullptr)
        {
            return; // nothing to print
        }

        recursivePrintToFile(t->left, out);

        out << t->key;
        for (const auto &[Avalue, Acount] : t->values)
        {
            out << " " << Avalue << " " << double(Acount);
        }
        out << std::endl;

        recursivePrintToFile(t->right, out);
    }

    Values &bracketHelper(AvlNode *&t, const Comparable &x)
    {
        if (t == nullptr)
        {
            t = new AvlNode{x, Valuetype{}, nullptr, nullptr, 0};
            return t->values; // a single node is always balanced
        }

        if (x < t->key)
        {
            Values &temp = bracketHelper(t->left, x);
            balance(t);
            return temp;
        }
        else if (t->key < x)
        {
            Values &temp = bracketHelper(t->right, x);
            balance(t);
            return temp;
        }
        else
        {
            return t->values;
        } // Duplicate; do nothing
    }

    /**
     * Internal method to remove from a subtree.
     * x is the item to remove.
     * t is the node that roots the subtree.
     * Set the new root of the subtree.
     */
    void remove(const Comparable &x, AvlNode *&t)
    {
        // same as in a binary search tree
        // Recursively find the node to delete using binary search.
        if (t == nullptr)
            return; // Item not found; do nothing

        // must be in left subtree
        if (x < t->key)
            return remove(x, t->left);

        // must be in right subtree
        if (t->key < x)
            return remove(x, t->right);

        // we get here only for t->key == x!!!
        // Do the deletion

        // Cases:

        if (t->left == nullptr && t->right == nullptr)
        {
            // A. No children: Just remove the node.
            delete t;
            t = nullptr;
            balance(root);
        }
        else if (t->left != nullptr && t->right != nullptr)
        {
            // C. Two children case: replace node with the smallest node in the right subtree.
            AvlNode *replacement = unlinkMinNode(t->right); // recursively find and unlink the smallest node in the right subtree

            // relink the replacement node in place of t (use t's children, delete the node t and link replacement instead)
            replacement->right = t->right;
            replacement->left = t->left;
            delete t;
            t = replacement;
            balance(root);
        }
        else
        {
            // B. One child case: replace the node with the only child.
            AvlNode *oldNode = t;
            t = (t->left != nullptr) ? t->left : t->right;
            delete oldNode;
            balance(root);
        }

        // don't forget to balance the AVL tree after the deletion!
    }

    AvlNode *unlinkMinNode(AvlNode *&t)
    {
        // special case: no root node
        if (t == nullptr)
            return nullptr;

        // base case: we have reached the minimum node
        if (t->left == nullptr)
        {
            AvlNode *min = t;
            // break the link in the parent node (this works because t is a reference) to unlink the node from the tree.
            // Note: The minimum can have a right child node which needs to go back in the tree!
            t = min->right;

            // return the found minimum node
            return min;
        }

        // recursively traverse down left (smaller values)
        return unlinkMinNode(t->left);
    }

    /**
     * Internal method to check if x is found in a subtree rooted at t.
     */
    bool contains(const Comparable &x, AvlNode *t) const
    {
        if (t == nullptr)
            return false;

        if (x == t->key)
            return true; // Element found.
        else if (x < t->key)
            return contains(x, t->left);
        else
            return contains(x, t->right);
    }

    AvlNode &find(const Comparable &x, AvlNode *t) const
    {
        if (t == nullptr)
            throw std::out_of_range("Key not found");

        if (x == t->key)
            return *t; // Element found.
        else if (x < t->key)
            return find(x, t->left);
        else
            return find(x, t->right);
    }

    /**
     * Internal method to make subtree empty.
     */
    void makeEmpty(AvlNode *&t)
    {
        if (t == nullptr)
            return;

        makeEmpty(t->left);
        makeEmpty(t->right);
        delete t;
        t = nullptr;
    }

    /**
     * Internal method to clone subtree.
     */
    AvlNode *clone(AvlNode *t) const
    {
        if (t == nullptr)
            return nullptr;

        return new AvlNode{t->key, t->values, clone(t->left), clone(t->right), t->height};
    }

    /**
     * Pretty print the tree structure
     * Uses preorder traversal with R and L swapped (NRL)
     *
     * Modified from: https://stackoverflow.com/questions/36802354/print-binary-tree-in-a-pretty-way-using-c
     */
    void prettyPrintTree(const std::string &prefix, const AvlNode *node, bool isRight) const
    {
        if (node == nullptr)
            return;

        std::cout << prefix;
        // Note: this uses unicode characters for the tree structure. They might not print correctly on
        // all systems (Windows!?!) and all types of output devices.
        std::cout << (isRight ? "├──" : "└──");
        // print the value of the node
        std::string myValues = "";
        for (const auto &pair : node->values)
        {
            myValues += pair.first + " ";
        }
        std::cout << node->key << ", " << myValues << std::endl;

        // enter the next tree level - left and right branch
        prettyPrintTree(prefix + (isRight ? "│   " : "    "), node->right, true);
        prettyPrintTree(prefix + (isRight ? "│   " : "    "), node->left, false);
    }

    // Balancing: AVL Rotations

    /**
     * Return the height of node t or -1 if nullptr.
     */
    int height(AvlNode *t) const
    {
        return t == nullptr ? -1 : t->height;
    }

    /**
     * 1. Performs rotations if the the the difference of the height stored in t's two child nodes
     *    more than ALLOWED_IMBALANCE.
     * 2. Updates the height information of the note t.
     *
     * Assumes that the high information in the child nodes is correct. This is guaranteed by calling
     * balance() recursively from the inserted node up to the tree node (see insert()). Rotations will
     * only be performed for node alpha (parent of the parent of the inserted node). For all other nodes,
     * only the height will be updated.
     */
    void balance(AvlNode *&t)
    {
        // special case: empty tree
        if (t == nullptr)
            return;

        if (height(t->left) - height(t->right) > ALLOWED_IMBALANCE) // unbalancing insertion was left
        {
            if (height(t->left->left) >= height(t->left->right))
                rotateWithLeftChild(t); // case 1 (outside)
            else
                doubleWithLeftChild(t); // case 2 (inside)
        }
        else if (height(t->right) - height(t->left) > ALLOWED_IMBALANCE) // unbalancing insertion was right
        {
            if (height(t->right->right) >= height(t->right->left))
                rotateWithRightChild(t); // case 4 (outside)
            else
                doubleWithRightChild(t); // case 3 (inside)
        }
        // else ... no imbalance was created

        // update height
        t->height = max(height(t->left), height(t->right)) + 1;
    }

    int max(int lhs, int rhs) const
    {
        return lhs > rhs ? lhs : rhs;
    }

    /**
     * Rotate binary tree node with left child.
     * For AVL trees, this is a single rotation for case 1.
     * Update heights, then set new root.
     */
    void rotateWithLeftChild(AvlNode *&k2)
    {
#ifdef DEBUG
        cout << "need to rotateWithLeftChild for node " << k2->key << endl;
        cout << "Before:" << endl;
        prettyPrintTree();
#endif

        AvlNode *k1 = k2->left;
        k2->left = k1->right;
        k1->right = k2;
        k2->height = max(height(k2->left), height(k2->right)) + 1;
        k1->height = max(height(k1->left), k2->height) + 1;
        k2 = k1;
#ifdef DEBUG
        cout << "After:" << endl;
        prettyPrintTree();
#endif
    }

    /**
     * Rotate binary tree node with right child.
     * For AVL trees, this is a single rotation for case 4.
     * Update heights, then set new root.
     */
    void rotateWithRightChild(AvlNode *&k1)
    {
#ifdef DEBUG
        cout << "need to rotateWithRightChild for node " << k1->key << endl;
        cout << "Before:" << endl;
        prettyPrintTree();

#endif

        AvlNode *k2 = k1->right;
        k1->right = k2->left;
        k2->left = k1;
        k1->height = max(height(k1->left), height(k1->right)) + 1;
        k2->height = max(height(k2->right), k1->height) + 1;
        k1 = k2;
#ifdef DEBUG
        cout << "After:" << endl;
        prettyPrintTree();
#endif
    }

    /**
     * Double rotate binary tree node: first left child.
     * with its right child; then node k3 with new left child.
     * For AVL trees, this is a double rotation for case 2.
     * Update heights, then set new root.
     */
    void doubleWithLeftChild(AvlNode *&k3)
    {
#ifdef DEBUG
        cout << "doubleWithLeftChild" << endl;
#endif
        rotateWithRightChild(k3->left);
        rotateWithLeftChild(k3);
    }

    /**
     * Double rotate binary tree node: first right child.
     * with its left child; then node k1 with new right child.
     * For AVL trees, this is a double rotation for case 3.
     * Update heights, then set new root.
     */
    void doubleWithRightChild(AvlNode *&k1)
    {
#ifdef DEBUG
        cout << "doubleWithRightChild" << endl;
#endif
        rotateWithLeftChild(k1->right);
        rotateWithRightChild(k1);
    }

#ifdef DEBUG
    /**
     * Check if the tree is balanced and that the height of the nodes is correct.
     * Throws an exception if the tree is not balanced or the height is wrong.
     * This function is not necessary in production code since the tree is always balanced.
     * It is only compiled when DEBUG is defined.
     */

    int check_balance(AvlNode *node)
    {
        if (node == nullptr)
        {
            return -1;
        }

        // use LRN traversal to check the balance of the tree
        int lHeight = check_balance(node->left) + 1;
        int rHeight = check_balance(node->right) + 1;

        if (std::abs(lHeight - rHeight) > ALLOWED_IMBALANCE)
        {
            throw std::runtime_error("tree is not balanced in node with key " + std::to_string(node->key) + ".");
        }

        int trueNodeHeight = std::max(lHeight, rHeight);

        if (trueNodeHeight != node->height)
        {
            throw std::runtime_error("node does not have correct height value in node with key " + std::to_string(node->key) + ".");
        }

        return trueNodeHeight;
    }
#endif
};

#endif