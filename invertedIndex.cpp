
#include "InvertedIndex.h"

void InvertedIndex::addDocument(int docId, const vector<string>& words) {
    for(const string& word : words) {
        index[word].insert(docId);
    }
}

set<int> InvertedIndex::search(const string& word) {
    if(index.find(word) != index.end()) {
        return index[word];
    }
    return set<int>(); // Return empty set
}

void InvertedIndex::clear() {
    index.clear();
}
