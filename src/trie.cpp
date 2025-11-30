#include "trie.h"
#include <algorithm>
#include <queue>

namespace SearchEngine {

Trie::Trie() : root_(std::make_unique<TrieNode>()) {}

void Trie::insert(const std::string& term, int frequency) {
    TrieNode* current = root_.get();
    
    for (char c : term) {
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = std::make_unique<TrieNode>();
        }
        current = current->children[c].get();
    }
    
    current->isEndOfWord = true;
    current->frequency += frequency;
}

std::vector<std::pair<std::string, int>> Trie::autocomplete(const std::string& prefix, int k) const {
    std::vector<std::pair<std::string, int>> suggestions;
    
    // Navigate to prefix node
    TrieNode* current = root_.get();
    for (char c : prefix) {
        if (current->children.find(c) == current->children.end()) {
            return suggestions; // Prefix not found
        }
        current = current->children[c].get();
    }
    
    // Collect all words with this prefix
    collectSuggestions(current, prefix, suggestions);
    
    // Sort by frequency (descending) and return top k
    std::sort(suggestions.begin(), suggestions.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    if (suggestions.size() > static_cast<size_t>(k)) {
        suggestions.resize(k);
    }
    
    return suggestions;
}

bool Trie::contains(const std::string& term) const {
    TrieNode* current = root_.get();
    
    for (char c : term) {
        if (current->children.find(c) == current->children.end()) {
            return false;
        }
        current = current->children[c].get();
    }
    
    return current->isEndOfWord;
}

void Trie::collectSuggestions(TrieNode* node, const std::string& prefix,
                              std::vector<std::pair<std::string, int>>& suggestions) const {
    if (node->isEndOfWord) {
        suggestions.push_back({prefix, node->frequency});
    }
    
    for (const auto& [c, child] : node->children) {
        collectSuggestions(child.get(), prefix + c, suggestions);
    }
}

} // namespace SearchEngine
