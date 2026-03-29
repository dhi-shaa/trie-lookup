#pragma once
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include "Node.hpp"

using namespace std;

class Trie {
private:
    Node* root;
    int size;

    static const char WILDCARD_QUESTION_MARK = '?';
    static const char WILDCARD_STAR = '*';

    Node* getNode(const string& str) const;
    void wildcardTraverse(const string& pattern, string& prefix, Node* root, int len, unordered_set<string>& matches) const;
    static void DFS(Node* root, const string& prefix, vector<string>& list);
    bool removeUtil(Node* node, const string& str, int level);

public:
    Trie();
    Trie(const vector<string>& words);

    void add(const string& str);
    bool contains(const string& str) const;
    vector<string> prefixedWords(const string& prefix) const;
    unordered_set<string> wildcardMatches(const string& pattern) const;
    void remove(const string& str);
    void clear();
    int getsize() const;
};
