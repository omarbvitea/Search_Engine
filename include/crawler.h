#ifndef CRAWLER_H
#define CRAWLER_H

#include <string>
#include <vector>
#include <unordered_set>
#include <queue>
#include <mutex>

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
    
    void crawl(const std::vector<std::string>& seedUrls);
    
    int getPagesCrawled() const { return pagesCrawled_; }
    
private:
    InvertedIndex& index_;
    Trie& trie_;
    CrawlOptions options_;
    
    std::unordered_set<std::string> visited_;
    std::queue<std::pair<std::string, int>> urlQueue_;
    std::mutex queueMutex_;
    std::mutex visitedMutex_;
    
    int pagesCrawled_;
    int nextDocID_;
    
    CrawledPage fetchPage(const std::string& url);
    
    void indexPage(const CrawledPage& page, int docID);
    
    void crawlWorker();
    
    bool shouldCrawl(const std::string& url);
    
    bool getNextUrl(std::string& url, int& depth);
    
    void addUrls(const std::vector<std::string>& urls, int depth);
};

}

#endif
