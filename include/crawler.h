#ifndef CRAWLER_H
#define CRAWLER_H

#include <string>
#include <vector>
#include <unordered_set>
#include <queue>
#include <mutex>
#include <memory>

namespace SearchEngine {

class InvertedIndex;
class Trie;

struct CrawlOptions {
    int maxDepth = 2;
    int maxPages = 100;
    int numThreads = 4;
    bool respectRobots = false;
};

struct CrawledPage {
    std::string url;
    std::string content;
    std::vector<std::string> links;
};

class Crawler {
public:
    Crawler(InvertedIndex& index, Trie& trie, const CrawlOptions& options = CrawlOptions());
    
    // Start crawling from a list of seed URLs
    void crawl(const std::vector<std::string>& seedUrls);
    
    // Get crawl statistics
    int getPagesCrawled() const { return pagesCrawled_; }
    
private:
    InvertedIndex& index_;
    Trie& trie_;
    CrawlOptions options_;
    
    std::unordered_set<std::string> visited_;
    std::queue<std::pair<std::string, int>> urlQueue_; // pair of (url, depth)
    std::mutex queueMutex_;
    std::mutex visitedMutex_;
    
    int pagesCrawled_;
    int nextDocID_;
    
    // Fetch and parse a single page
    CrawledPage fetchPage(const std::string& url);
    
    // Index a page
    void indexPage(const CrawledPage& page, int docID);
    
    // Worker thread function
    void crawlWorker();
    
    // Check if URL should be crawled
    bool shouldCrawl(const std::string& url);
    
    // Get next URL from queue (thread-safe)
    bool getNextUrl(std::string& url, int& depth);
    
    // Add URLs to queue (thread-safe)
    void addUrls(const std::vector<std::string>& urls, int depth);
};

} // namespace SearchEngine

#endif // CRAWLER_H
