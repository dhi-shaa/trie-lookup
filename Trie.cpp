#include "Trie.hpp"

Trie::Trie() {
    root = new Node();
    size = 0;
}

Trie::Trie(const vector<string>& words) : Trie() {
    for (const string& s : words) {
        add(s);
    }
}

void Trie::add(const string& str) {
    Node* curr = root;
    for (char ch : str) {
        if (curr->children.find(ch) == curr->children.end()) {
            curr->children[ch] = new Node();
        }
        curr = curr->children[ch];
    }
    if (!curr->isEnd) {
        size++;
    }
    curr->isEnd = true;
}

Node* Trie::getNode(const string& str) const {
    Node* node = root;
    for (char ch : str) {
        auto it = node->children.find(ch);
        if (it == node->children.end()) return nullptr;
        node = it->second;
    }
    return node;
}

unordered_set<string> Trie::wildcardMatches(const string& pattern) const {
    unordered_set<string> matches;
    string prefix;
    wildcardTraverse(pattern, prefix, root, 0, matches);
    return matches;
}

void Trie::wildcardTraverse(const string& pattern, string& prefix, Node* root, int len, unordered_set<string>& matches) const {
    if (!root) return;
    if (len == pattern.length()) {
        if (root->isEnd) matches.insert(prefix);
        return;
    }

    char ch = pattern[len];
    if (ch == WILDCARD_QUESTION_MARK) {
        for (auto& [key, child] : root->children) {
            prefix.push_back(key);
            wildcardTraverse(pattern, prefix, child, len + 1, matches);
            prefix.pop_back();
        }
    } else if (ch == WILDCARD_STAR) {
        wildcardTraverse(pattern, prefix, root, len + 1, matches);
        for (auto& [key, child] : root->children) {
            prefix.push_back(key);
            wildcardTraverse(pattern, prefix, child, len, matches);
            prefix.pop_back();
        }
    } else {
        prefix.push_back(ch);
        auto it = root->children.find(ch);
        wildcardTraverse(pattern, prefix, it != root->children.end() ? it->second : nullptr, len + 1, matches);
        prefix.pop_back();
    }
}

bool Trie::contains(const string& str) const {
    Node* node = getNode(str);
    return node && node->isEnd;
}

vector<string> Trie::prefixedWords(const string& prefix) const {
    Node* curr = getNode(prefix);
    vector<string> result;
    DFS(curr, prefix, result);
    return result;
}

void Trie::DFS(Node* root, const string& prefix, vector<string>& list) {
    if (!root) return;
    if (root->isEnd) list.push_back(prefix);
    for (auto& [ch, child] : root->children) {
        DFS(child, prefix + ch, list);
    }
}

bool Trie::removeUtil(Node* node, const string& str, int level) {
    if (!node) return false;
    if (level == str.length()) {
        if (node->isEnd) {
            node->isEnd = false;
            return node->children.empty();
        }
    } else {
        char ch = str[level];
        if (removeUtil(node->children[ch], str, level + 1)) {
            node->children.erase(ch);
            return !node->isEnd && node->children.empty();
        }
    }
    return false;
}

void Trie::remove(const string& str) {
    if (contains(str)) {
        removeUtil(root, str, 0);
        size--;
    }
}

void Trie::clear() {
    root->children.clear();
    size = 0;
}

int Trie::getsize() const {
    return size;
}
