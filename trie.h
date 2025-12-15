

#ifndef TRIE_H
#define TRIE_H

#include <unordered_map>
#include <vector>
#include <string>
using namespace std;

class TrieNode {
public:
    unordered_map<char, TrieNode*> children;
    bool isEnd;

    TrieNode() : isEnd(false) {}
};

class Trie {
private:
    TrieNode* root;

    void collectWords(TrieNode* node, string prefix, vector<string>& results);

public:
    Trie();
    void insert(const string& word);
    vector<string> searchPrefix(const string& prefix);
    bool search(const string& word);
};

#endif
