#include "Node.hpp"

Node::Node() : isEnd(false) {
    // Using unordered_map with default capacity
    children = unordered_map<char, Node*>();
}
