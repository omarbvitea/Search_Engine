#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <string>
#include <unordered_map>
#include <map>
#include <vector>
#include <mutex>

namespace SearchEngine {

class InvertedIndex {
public:
    InvertedIndex();
    
    // Add a term occurrence to a document
    void add_term(const std::string& term, int docID);
    
    // Finalize a document after all terms added
    void finalize_document(int docID, const std::string& url, int totalTerms);
    
    // Get posting list for a term (docID -> frequency)
    std::map<int, int> get_postings(const std::string& term) const;
    
    // Get total number of documents
    int get_document_count() const;
    
    // Get document frequency (number of documents containing term)
    int get_document_frequency(const std::string& term) const;
    
    // Get document info
    std::string get_document_url(int docID) const;
    int get_document_length(int docID) const;
    
    // Serialization
    void save_to_disk(const std::string& filename) const;
    void load_from_disk(const std::string& filename);
    
    // Get all terms (for Trie building)
    std::vector<std::string> get_all_terms() const;
    
private:
    // Inverted index: term -> (docID -> frequency)
    std::unordered_map<std::string, std::map<int, int>> index_;
    
    // Document metadata
    struct DocumentInfo {
        std::string url;
        int totalTerms;
    };
    std::unordered_map<int, DocumentInfo> documents_;
    
    // Thread safety
    mutable std::mutex mutex_;
};

} // namespace SearchEngine

#endif // INVERTED_INDEX_H
