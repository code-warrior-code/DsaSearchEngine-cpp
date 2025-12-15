
#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include <vector>
using namespace std;

struct SearchResult {
    string title;
    string snippet;
    double score;
};

class SearchEngine {
private:
    vector<pair<string, string>> documents;

public:
    SearchEngine();
    void loadFromFile(const string& filename);
    void addDocument(const string& title, const string& content);
    vector<SearchResult> search(const string& query);
    vector<string> autoComplete(const string& prefix);

private:
    vector<string> tokenize(const string& text);
    double calculateRelevance(const string& doc, const string& query);
    bool containsPhrase(const string& doc, const string& phrase);
    bool containsAllWords(const string& doc, const vector<string>& words);
    string generateSnippet(const string& content, const string& query);
};

#endif
