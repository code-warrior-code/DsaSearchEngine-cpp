
#include "SearchEngine.h"
#include "Trie.h"
#include <algorithm>
#include <sstream>
#include <cctype>
#include <iostream>
#include <fstream>
#include <unordered_set>
using namespace std;

// Constructor
SearchEngine::SearchEngine() {
    // Can initialize if needed
}

// Load data from file
void SearchEngine::loadFromFile(const string& filename) {
    ifstream file(filename);
    if(!file.is_open()) {
        cout << "ERROR: Could not open data file: " << filename << endl;
        return;
    }

    string line;
    string currentTitle = "";
    string currentContent = "";
    bool inContent = false;
    int docCount = 0;

    while(getline(file, line)) {
        // Check for title line
        if(line.find("title:") == 0) {
            // Save previous document if exists
            if(!currentTitle.empty()) {
                addDocument(currentTitle, currentContent);
                docCount++;
                currentContent = "";
            }
            currentTitle = line.substr(7); // Remove "title: "
            inContent = false;
        }
        // Check for content line
        else if(line.find("content:") == 0) {
            currentContent = line.substr(9); // Remove "content: "
            inContent = true;
        }
        // Continue content if we're in content section
        else if(inContent && !line.empty()) {
            currentContent += " " + line;
        }
    }

    // Add last document
    if(!currentTitle.empty()) {
        addDocument(currentTitle, currentContent);
        docCount++;
    }

    file.close();
    cout << "Loaded " << docCount << " documents from " << filename << endl;
}

// Add document function
void SearchEngine::addDocument(const string& title, const string& content) {
    documents.push_back({title, content});
}

// Search function
vector<SearchResult> SearchEngine::search(const string& query) {
    vector<SearchResult> results;

    for(const auto& doc : documents) {
        double score = 0.0;

        // Check if document contains exact phrase
        if(containsPhrase(doc.second, query)) {
            score += 2.0;
        }

        // Check if contains all words
        vector<string> queryWords = tokenize(query);
        if(containsAllWords(doc.second, queryWords)) {
            score += 1.0;
        }

        // Calculate relevance score
        score += calculateRelevance(doc.second, query);

        // Bonus for title matches
        string titleLower = doc.first;
        transform(titleLower.begin(), titleLower.end(), titleLower.begin(), ::tolower);
        string queryLower = query;
        transform(queryLower.begin(), queryLower.end(), queryLower.begin(), ::tolower);

        if(titleLower.find(queryLower) != string::npos) {
            score += 1.5;
        }

        if(score > 0.3) {
            SearchResult sr;
            sr.title = doc.first;
            sr.snippet = generateSnippet(doc.second, query);
            sr.score = score;
            results.push_back(sr);
        }
    }

    // Sort by score (highest first)
    sort(results.begin(), results.end(),
         [](const SearchResult& a, const SearchResult& b) {
             return a.score > b.score;
         });

    return results;
}

// Tokenize function
vector<string> SearchEngine::tokenize(const string& text) {
    vector<string> tokens;
    stringstream ss(text);
    string word;

    while(ss >> word) {
        // Remove punctuation and convert to lowercase
        word.erase(remove_if(word.begin(), word.end(), ::ispunct), word.end());
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        if(!word.empty()) tokens.push_back(word);
    }

    return tokens;
}

// Check if document contains exact phrase
bool SearchEngine::containsPhrase(const string& doc, const string& phrase) {
    string docLower = doc;
    string phraseLower = phrase;

    transform(docLower.begin(), docLower.end(), docLower.begin(), ::tolower);
    transform(phraseLower.begin(), phraseLower.end(), phraseLower.begin(), ::tolower);

    phraseLower.erase(remove_if(phraseLower.begin(), phraseLower.end(), ::ispunct), phraseLower.end());

    return docLower.find(phraseLower) != string::npos;
}

// Check if document contains all query words
bool SearchEngine::containsAllWords(const string& doc, const vector<string>& words) {
    string docLower = doc;
    transform(docLower.begin(), docLower.end(), docLower.begin(), ::tolower);

    for(const string& word : words) {
        string cleanWord = word;
        cleanWord.erase(remove_if(cleanWord.begin(), cleanWord.end(), ::ispunct), cleanWord.end());

        if(docLower.find(cleanWord) == string::npos) {
            return false;
        }
    }
    return true;
}

// Calculate relevance
double SearchEngine::calculateRelevance(const string& doc, const string& query) {
    vector<string> docWords = tokenize(doc);
    vector<string> queryWords = tokenize(query);

    if(queryWords.empty() || docWords.empty()) return 0.0;

    double score = 0.0;

    for(const string& qWord : queryWords) {
        int count = 0;
        for(const string& dWord : docWords) {
            if(dWord.find(qWord) != string::npos || qWord.find(dWord) != string::npos) {
                count++;
            }
        }
        score += (count * 1.0) / docWords.size();
    }

    // Normalize
    score /= queryWords.size();

    return score;
}

// Generate snippet
string SearchEngine::generateSnippet(const string& content, const string& query) {
    string contentLower = content;
    transform(contentLower.begin(), contentLower.end(), contentLower.begin(), ::tolower);

    // Try to find exact phrase first
    if(containsPhrase(content, query)) {
        size_t pos = contentLower.find(query);
        if(pos != string::npos) {
            int start = max(0, (int)pos - 50);
            int end = min((int)content.length(), start + 100);

            // Ensure we don't cut words
            while(start > 0 && content[start] != ' ') start--;
            while(end < content.length() && content[end] != ' ') end++;

            string snippet = content.substr(start, end - start);
            return snippet + "...";
        }
    }

    // Fallback to word-based snippet
    vector<string> words = tokenize(content);
    vector<string> queryWords = tokenize(query);

    if(words.empty()) return "";

    // Find best position with most query words
    int bestPos = 0;
    int maxMatches = 0;

    for(size_t i = 0; i < words.size(); i++) {
        int matches = 0;
        for(const string& qWord : queryWords) {
            if(words[i].find(qWord) != string::npos) {
                matches++;
            }
        }

        if(matches > maxMatches) {
            maxMatches = matches;
            bestPos = i;
        }
    }

    // Generate snippet around best position
    int start = max(0, bestPos - 3);
    int end = min((int)words.size(), start + 7);

    string snippet;
    for(int i = start; i < end; i++) {
        snippet += words[i] + " ";
    }

    return snippet + "...";
}

// Auto-complete function
vector<string> SearchEngine::autoComplete(const string& prefix) {
    Trie trie;
    for(const auto& doc : documents) {
        vector<string> words = tokenize(doc.first + " " + doc.second);
        for(const string& word : words) {
            if(word.length() > 2) {
                trie.insert(word);
            }
        }
    }
    return trie.searchPrefix(prefix);
}

