#pragma once
#include <unordered_map>

using namespace std;

/**
 * A node of the trie
 */
class Node {
public:
    unordered_map<char, Node*> children;  // Children nodes
    bool isEnd;                           // Marks end of word

    Node();  // Constructor
};
