#include "inverted_index.h"
#include <fstream>
#include <iostream>

namespace SearchEngine {

InvertedIndex::InvertedIndex() {}

void InvertedIndex::add_term(const std::string& term, int docID) {
    std::lock_guard<std::mutex> lock(mutex_);
    index_[term][docID]++;
}

void InvertedIndex::finalize_document(int docID, const std::string& url, int totalTerms) {
    std::lock_guard<std::mutex> lock(mutex_);
    documents_[docID] = {url, totalTerms};
}

std::map<int, int> InvertedIndex::get_postings(const std::string& term) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = index_.find(term);
    if (it != index_.end()) {
        return it->second;
    }
    return std::map<int, int>();
}

int InvertedIndex::get_document_count() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return documents_.size();
}

int InvertedIndex::get_document_frequency(const std::string& term) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = index_.find(term);
    if (it != index_.end()) {
        return it->second.size();
    }
    return 0;
}

std::string InvertedIndex::get_document_url(int docID) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = documents_.find(docID);
    if (it != documents_.end()) {
        return it->second.url;
    }
    return "";
}

int InvertedIndex::get_document_length(int docID) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = documents_.find(docID);
    if (it != documents_.end()) {
        return it->second.totalTerms;
    }
    return 0;
}

void InvertedIndex::save_to_disk(const std::string& filename) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ofstream out(filename, std::ios::binary);
    
    if (!out) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }
    
    // Write number of documents
    int numDocs = documents_.size();
    out.write(reinterpret_cast<const char*>(&numDocs), sizeof(numDocs));
    
    // Write document metadata
    for (const auto& [docID, info] : documents_) {
        out.write(reinterpret_cast<const char*>(&docID), sizeof(docID));
        
        int urlLen = info.url.length();
        out.write(reinterpret_cast<const char*>(&urlLen), sizeof(urlLen));
        out.write(info.url.c_str(), urlLen);
        
        out.write(reinterpret_cast<const char*>(&info.totalTerms), sizeof(info.totalTerms));
    }
    
    // Write number of terms
    int numTerms = index_.size();
    out.write(reinterpret_cast<const char*>(&numTerms), sizeof(numTerms));
    
    // Write inverted index
    for (const auto& [term, postings] : index_) {
        int termLen = term.length();
        out.write(reinterpret_cast<const char*>(&termLen), sizeof(termLen));
        out.write(term.c_str(), termLen);
        
        int numPostings = postings.size();
        out.write(reinterpret_cast<const char*>(&numPostings), sizeof(numPostings));
        
        for (const auto& [docID, freq] : postings) {
            out.write(reinterpret_cast<const char*>(&docID), sizeof(docID));
            out.write(reinterpret_cast<const char*>(&freq), sizeof(freq));
        }
    }
    
    out.close();
    std::cout << "Index saved to " << filename << std::endl;
}

void InvertedIndex::load_from_disk(const std::string& filename) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ifstream in(filename, std::ios::binary);
    
    if (!in) {
        std::cerr << "Error: Could not open file for reading: " << filename << std::endl;
        return;
    }
    
    index_.clear();
    documents_.clear();
    
    // Read number of documents
    int numDocs;
    in.read(reinterpret_cast<char*>(&numDocs), sizeof(numDocs));
    
    // Read document metadata
    for (int i = 0; i < numDocs; ++i) {
        int docID;
        in.read(reinterpret_cast<char*>(&docID), sizeof(docID));
        
        int urlLen;
        in.read(reinterpret_cast<char*>(&urlLen), sizeof(urlLen));
        
        std::string url(urlLen, '\0');
        in.read(&url[0], urlLen);
        
        int totalTerms;
        in.read(reinterpret_cast<char*>(&totalTerms), sizeof(totalTerms));
        
        documents_[docID] = {url, totalTerms};
    }
    
    // Read number of terms
    int numTerms;
    in.read(reinterpret_cast<char*>(&numTerms), sizeof(numTerms));
    
    // Read inverted index
    for (int i = 0; i < numTerms; ++i) {
        int termLen;
        in.read(reinterpret_cast<char*>(&termLen), sizeof(termLen));
        
        std::string term(termLen, '\0');
        in.read(&term[0], termLen);
        
        int numPostings;
        in.read(reinterpret_cast<char*>(&numPostings), sizeof(numPostings));
        
        for (int j = 0; j < numPostings; ++j) {
            int docID, freq;
            in.read(reinterpret_cast<char*>(&docID), sizeof(docID));
            in.read(reinterpret_cast<char*>(&freq), sizeof(freq));
            
            index_[term][docID] = freq;
        }
    }
    
    in.close();
    std::cout << "Index loaded from " << filename << std::endl;
    std::cout << "Documents: " << documents_.size() << ", Terms: " << index_.size() << std::endl;
}

std::vector<std::string> InvertedIndex::get_all_terms() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> terms;
    terms.reserve(index_.size());
    
    for (const auto& [term, _] : index_) {
        terms.push_back(term);
    }
    
    return terms;
}

} // namespace SearchEngine
