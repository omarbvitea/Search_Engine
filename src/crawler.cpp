#include "crawler.h"
#include "inverted_index.h"
#include "trie.h"
#include "utils.h"
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>
#include <sstream>

namespace SearchEngine {

Crawler::Crawler(InvertedIndex& index, Trie& trie, const CrawlOptions& options)
    : index_(index), trie_(trie), options_(options), pagesCrawled_(0), nextDocID_(0) {}

void Crawler::crawl(const std::vector<std::string>& seedUrls) {
    // Initialize queue with seed URLs
    addUrls(seedUrls, 0);
    
    std::cout << "Starting crawl with " << seedUrls.size() << " seed URLs" << std::endl;
    std::cout << "Max depth: " << options_.maxDepth << ", Max pages: " << options_.maxPages << std::endl;
    
    // Create worker threads
    std::vector<std::thread> workers;
    for (int i = 0; i < options_.numThreads; ++i) {
        workers.emplace_back(&Crawler::crawlWorker, this);
    }
    
    // Wait for all workers to complete
    for (auto& worker : workers) {
        worker.join();
    }
    
    std::cout << "\nCrawl complete. Pages crawled: " << pagesCrawled_ << std::endl;
}

void Crawler::crawlWorker() {
    while (true) {
        std::string url;
        int depth;
        
        if (!getNextUrl(url, depth)) {
            break; // No more URLs to process
        }
        
        if (depth > options_.maxDepth) {
            continue;
        }
        
        if (pagesCrawled_ >= options_.maxPages) {
            break;
        }
        
        try {
            // Fetch and parse page
            CrawledPage page = fetchPage(url);
            
            // Index the page
            int docID = nextDocID_++;
            indexPage(page, docID);
            pagesCrawled_++;
            
            std::cout << "[" << pagesCrawled_ << "/" << options_.maxPages << "] Crawled: " << url << std::endl;
            
            // Add links to queue if not at max depth
            if (depth < options_.maxDepth) {
                addUrls(page.links, depth + 1);
            }
            
            // Small delay to avoid overwhelming resources
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            
        } catch (const std::exception& e) {
            std::cerr << "Error crawling " << url << ": " << e.what() << std::endl;
        }
    }
}

CrawledPage Crawler::fetchPage(const std::string& url) {
    CrawledPage page;
    page.url = url;
    
    if (isFileUrl(url)) {
        // Read local file
        std::string filePath = urlToFilePath(url);
        std::ifstream file(filePath);
        
        if (!file) {
            throw std::runtime_error("Could not open file: " + filePath);
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string html = buffer.str();
        
        // Extract text and links
        page.content = removeHtmlTags(html);
        page.links = extractLinks(html, url);
        
    } else {
        // For HTTP(S) URLs, we would use libcurl here
        // For now, throw an error or skip
        throw std::runtime_error("HTTP(S) crawling not implemented (libcurl required)");
    }
    
    return page;
}

void Crawler::indexPage(const CrawledPage& page, int docID) {
    // Tokenize the content
    std::vector<std::string> tokens = tokenize(page.content);
    
    // Add terms to inverted index
    std::unordered_map<std::string, int> termFrequency;
    for (const std::string& term : tokens) {
        if (term.length() >= 2) { // Skip very short terms
            index_.add_term(term, docID);
            termFrequency[term]++;
        }
    }
    
    // Finalize document
    index_.finalize_document(docID, page.url, tokens.size());
    
    // Add terms to trie
    for (const auto& [term, freq] : termFrequency) {
        trie_.insert(term, freq);
    }
}

bool Crawler::shouldCrawl(const std::string& url) {
    std::lock_guard<std::mutex> lock(visitedMutex_);
    
    if (visited_.find(url) != visited_.end()) {
        return false;
    }
    
    visited_.insert(url);
    return true;
}

bool Crawler::getNextUrl(std::string& url, int& depth) {
    std::lock_guard<std::mutex> lock(queueMutex_);
    
    if (urlQueue_.empty()) {
        return false;
    }
    
    auto [nextUrl, nextDepth] = urlQueue_.front();
    urlQueue_.pop();
    
    url = nextUrl;
    depth = nextDepth;
    return true;
}

void Crawler::addUrls(const std::vector<std::string>& urls, int depth) {
    for (const std::string& url : urls) {
        if (shouldCrawl(url)) {
            std::lock_guard<std::mutex> lock(queueMutex_);
            urlQueue_.push({url, depth});
        }
    }
}

} // namespace SearchEngine
