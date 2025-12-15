
#ifndef RANKING_H
#define RANKING_H

#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

class Ranker {
public:
    struct DocumentStats {
        int wordCount;
        unordered_map<string, int> wordFrequency;
    };

    double calculateTF_IDF(const string& word,
                          const DocumentStats& doc,
                          int totalDocs,
                          int docsContainingWord);

    double calculateBM25(const string& query,
                        const DocumentStats& doc,
                        const unordered_map<string, int>& docFreq,
                        int totalDocs,
                        double avgDocLength);

    double cosineSimilarity(const vector<double>& v1,
                           const vector<double>& v2);
};

#endif
