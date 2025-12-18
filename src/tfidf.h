#ifndef TFIDF_H
#define TFIDF_H

#include <string>
#include <sstream>
#include <map>
#include <cmath>
#include <vector>
#include <algorithm>

// =====================================================
// Auto-generated model parameters (TF-IDF)
// Do not edit manually unless regenerating the model

inline const int VOCAB_SIZE = 2;

inline const std::map<std::string, int> VOCABULARY = {
    {"time", 0},
    {"weather", 1},
};

inline const float IDF_VALUES[] = {
    1.693147f,  // time
    1.693147f,  // weather
};

enum Intent {
    TIME = 0,
    WEATHER = 1,
    NONSENSE = 2,
};

// =====================================================

inline std::string preprocessText(const String& text) {
    std::string ptext = std::string(text.c_str());
    
    std::transform(ptext.begin(), ptext.end(), ptext.begin(), ::tolower);

    for (int i = 0, len = ptext.size(); i < len; i++) {
        if (ispunct(ptext[i])) {
            ptext.erase(i--, 1);
            len = ptext.size();
        }
    }

    return ptext;
}

inline std::vector<float> tfidfVectorize(const String& text) {
    std::string ptext = preprocessText(text);

    std::map<std::string, int> term_counts;
    int total_terms = 0;

    std::stringstream ss(ptext);
    std::string term;
    
    while (ss >> term) {
        if (VOCABULARY.count(term)) {
            term_counts[term]++;
            total_terms++;
        }
    }

    std::vector<float> tfidf_vector(VOCAB_SIZE, 0.0f);

    if (total_terms == 0) {
        return tfidf_vector;
    }

    for (const auto& pair : term_counts) {
        const std::string& curr_term = pair.first;
        int count = pair.second;

        int index = VOCABULARY.at(curr_term); 
        float idf = IDF_VALUES[index];

        // TF calculation
        float tf = (float) count / total_terms;

        // TF-IDF calculation
        float tfidf = tf * idf;

        tfidf_vector[index] = tfidf;
    }

    // L2 normalization 
    float norm = 0.0f;
    for (float val : tfidf_vector) {
        norm += val * val;
    }
    norm = std::sqrt(norm);

    if (norm > 0.0f) {
        for (float& val : tfidf_vector) {
            val /= norm;
        }
    }

    return tfidf_vector;
}

#endif