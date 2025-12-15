

#include "Ranking.h"
#include <cmath>

double Ranker::calculateTF_IDF(const string& word,
                              const DocumentStats& doc,
                              int totalDocs,
                              int docsContainingWord) {
    // Term Frequency
    double tf = 0.0;
    if(doc.wordFrequency.find(word) != doc.wordFrequency.end()) {
        tf = doc.wordFrequency.at(word) / (double)doc.wordCount;
    }

    // Inverse Document Frequency
    double idf = log((totalDocs + 1.0) / (docsContainingWord + 1.0)) + 1.0;

    return tf * idf;
}

double Ranker::cosineSimilarity(const vector<double>& v1,
                               const vector<double>& v2) {
    if(v1.size() != v2.size() || v1.empty()) return 0.0;

    double dot = 0.0, norm1 = 0.0, norm2 = 0.0;
    for(size_t i = 0; i < v1.size(); i++) {
        dot += v1[i] * v2[i];
        norm1 += v1[i] * v1[i];
        norm2 += v2[i] * v2[i];
    }

    if(norm1 == 0.0 || norm2 == 0.0) return 0.0;
    return dot / (sqrt(norm1) * sqrt(norm2));
}
