#include "search_engine.h"
#include "inverted_index.h"
#include "trie.h"
#include "utils.h"
#include <cmath>
#include <queue>
#include <unordered_map>
#include <algorithm>

namespace SearchEngine {

SearchEngineCore::SearchEngineCore() 
    : index_(std::make_unique<InvertedIndex>()),
      trie_(std::make_unique<Trie>()) {}

bool SearchEngineCore::loadIndex(const std::string& filename) {
    try {
        index_->load_from_disk(filename);
        
        // Rebuild trie from index
        auto terms = index_->get_all_terms();
        for (const auto& term : terms) {
            int df = index_->get_document_frequency(term);
            trie_->insert(term, df);
        }
        
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

void SearchEngineCore::saveIndex(const std::string& filename) {
    index_->save_to_disk(filename);
}

std::vector<SearchResult> SearchEngineCore::search(const std::string& query, int k) {
    // Tokenize query
    std::vector<std::string> queryTerms = tokenize(query);
    
    if (queryTerms.empty()) {
        return {};
    }
    
    // Calculate scores for each document
    std::unordered_map<int, double> docScores;
    
    for (const std::string& term : queryTerms) {
        auto postings = index_->get_postings(term);
        
        for (const auto& [docID, freq] : postings) {
            double tfidf = calculateTFIDF(term, docID, freq);
            docScores[docID] += tfidf;
        }
    }
    
    // Use min-heap to get top-k results (O(n log k))
    auto cmp = [](const SearchResult& a, const SearchResult& b) {
        return a.score > b.score; // Min-heap (smallest on top)
    };
    std::priority_queue<SearchResult, std::vector<SearchResult>, decltype(cmp)> minHeap(cmp);
    
    for (const auto& [docID, score] : docScores) {
        SearchResult result;
        result.docID = docID;
        result.url = index_->get_document_url(docID);
        result.score = score;
        
        if (minHeap.size() < static_cast<size_t>(k)) {
            minHeap.push(result);
        } else if (score > minHeap.top().score) {
            minHeap.pop();
            minHeap.push(result);
        }
    }
    
    // Extract results and sort in descending order
    std::vector<SearchResult> results;
    while (!minHeap.empty()) {
        results.push_back(minHeap.top());
        minHeap.pop();
    }
    
    std::reverse(results.begin(), results.end());
    
    return results;
}

std::vector<std::pair<std::string, int>> SearchEngineCore::autocomplete(const std::string& prefix, int k) {
    return trie_->autocomplete(prefix, k);
}

double SearchEngineCore::calculateTFIDF(const std::string& term, int docID, int termFreq) {
    // TF = term frequency in document / total terms in document
    int docLength = index_->get_document_length(docID);
    double tf = (docLength > 0) ? static_cast<double>(termFreq) / docLength : 0.0;
    
    // IDF = log(total documents / documents containing term)
    int totalDocs = index_->get_document_count();
    int docFreq = index_->get_document_frequency(term);
    double idf = (docFreq > 0) ? std::log(static_cast<double>(totalDocs) / docFreq) : 0.0;
    
    return tf * idf;
}

} // namespace SearchEngine
