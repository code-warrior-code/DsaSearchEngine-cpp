
#include "Trie.h"
#include <iostream>
using namespace std;

Trie::Trie() {
    root = new TrieNode();
}

void Trie::insert(const string& word) {
    TrieNode* current = root;
    for(char ch : word) {
        if(current->children.find(ch) == current->children.end()) {
            current->children[ch] = new TrieNode();
        }
        current = current->children[ch];
    }
    current->isEnd = true;
}

bool Trie::search(const string& word) {
    TrieNode* current = root;
    for(char ch : word) {
        if(current->children.find(ch) == current->children.end()) {
            return false;
        }
        current = current->children[ch];
    }
    return current->isEnd;
}

void Trie::collectWords(TrieNode* node, string prefix, vector<string>& results) {
    if(node->isEnd) {
        results.push_back(prefix);
    }

    for(auto& pair : node->children) {
        collectWords(pair.second, prefix + pair.first, results);
    }
}

vector<string> Trie::searchPrefix(const string& prefix) {
    vector<string> results;
    TrieNode* current = root;

    // Traverse to the end of prefix
    for(char ch : prefix) {
        if(current->children.find(ch) == current->children.end()) {
            return results;
        }
        current = current->children[ch];
    }

    // Collect all words with this prefix
    collectWords(current, prefix, results);
    return results;
}
