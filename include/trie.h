#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

namespace SearchEngine {

class Trie {
public:
    Trie();
    
    // Insert a term with its frequency
    void insert(const std::string& term, int frequency = 1);
    
    // Get autocomplete suggestions for a prefix
    std::vector<std::pair<std::string, int>> autocomplete(const std::string& prefix, int k) const;
    
    // Check if term exists
    bool contains(const std::string& term) const;
    
private:
    struct TrieNode {
        std::unordered_map<char, std::unique_ptr<TrieNode>> children;
        bool isEndOfWord;
        int frequency;
        
        TrieNode() : isEndOfWord(false), frequency(0) {}
    };
    
    std::unique_ptr<TrieNode> root_;
    
    // Helper function for autocomplete
    void collectSuggestions(TrieNode* node, const std::string& prefix, 
                           std::vector<std::pair<std::string, int>>& suggestions) const;
};

} // namespace SearchEngine

#endif // TRIE_H
