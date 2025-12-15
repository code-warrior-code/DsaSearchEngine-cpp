
#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <unordered_map>
#include <string>
#include <vector>
#include <set>
using namespace std;

class InvertedIndex {
private:
    unordered_map<string, set<int>> index; // word -> doc IDs

public:
    void addDocument(int docId, const vector<string>& words);
    set<int> search(const string& word);
    void clear();
};

#endif
