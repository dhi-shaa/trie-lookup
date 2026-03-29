#pragma once
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

/**
 * Abstract interface for a Trie
 */
class TrieInterface {
public:
    virtual ~TrieInterface() = default;

    // Adds a string to the trie
    virtual void add(const string& str) = 0;

    // Returns true if the trie contains the given string
    virtual bool contains(const string& str) const = 0;

    // Returns all strings that start with the given prefix
    virtual vector<string> prefixedWords(const string& prefix) const = 0;

    // Returns all strings matching the pattern with wildcards
    virtual unordered_set<string> wildcardMatches(const string& pattern) const = 0;

    // Removes all words from the trie
    virtual void clear() = 0;

    // Returns the number of unique words in the trie
    virtual int size() const = 0;

    // Removes a specific word from the trie
    virtual void remove(const string& str) = 0;
};
