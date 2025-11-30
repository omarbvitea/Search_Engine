#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include <vector>
#include <memory>

namespace SearchEngine {

class InvertedIndex;
class Trie;

struct SearchResult {
    int docID;
    std::string url;
    double score;
};

class SearchEngineCore {
public:
    SearchEngineCore();
    
    // Load index from disk
    bool loadIndex(const std::string& filename);
    
    // Save index to disk
    void saveIndex(const std::string& filename);
    
    // Perform a search query
    std::vector<SearchResult> search(const std::string& query, int k = 10);
    
    // Get autocomplete suggestions
    std::vector<std::pair<std::string, int>> autocomplete(const std::string& prefix, int k = 5);
    
    // Get inverted index (for crawling)
    InvertedIndex& getIndex() { return *index_; }
    
    // Get trie (for crawling)
    Trie& getTrie() { return *trie_; }
    
private:
    std::unique_ptr<InvertedIndex> index_;
    std::unique_ptr<Trie> trie_;
    
    // Calculate TF-IDF score for a term in a document
    double calculateTFIDF(const std::string& term, int docID, int termFreq);
};

} // namespace SearchEngine

#endif // SEARCH_ENGINE_H
