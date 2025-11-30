#include "search_engine.h"
#include "crawler.h"
#include "inverted_index.h"
#include "trie.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>

using namespace SearchEngine;

void printUsage() {
    std::cout << "Usage:\n";
    std::cout << "  Crawl mode:\n";
    std::cout << "    ./search_engine crawl <urls_file> [options]\n";
    std::cout << "    Options:\n";
    std::cout << "      --depth <n>       Maximum crawl depth (default: 2)\n";
    std::cout << "      --max-pages <n>   Maximum pages to crawl (default: 100)\n";
    std::cout << "      --threads <n>     Number of worker threads (default: 4)\n";
    std::cout << "\n";
    std::cout << "  Search mode:\n";
    std::cout << "    ./search_engine query \"<search terms>\" [options]\n";
    std::cout << "    Options:\n";
    std::cout << "      -k <n>            Number of results to return (default: 10)\n";
    std::cout << "\n";
    std::cout << "  Autocomplete mode:\n";
    std::cout << "    ./search_engine autocomplete \"<prefix>\" [options]\n";
    std::cout << "    Options:\n";
    std::cout << "      -k <n>            Number of suggestions to return (default: 5)\n";
    std::cout << "\n";
}

std::vector<std::string> readUrlsFromFile(const std::string& filename) {
    std::vector<std::string> urls;
    std::ifstream file(filename);
    
    if (!file) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return urls;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines and comments
        if (!line.empty() && line[0] != '#') {
            urls.push_back(line);
        }
    }
    
    return urls;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    
    std::string mode = argv[1];
    
    if (mode == "crawl") {
        if (argc < 3) {
            std::cerr << "Error: URLs file required for crawl mode\n";
            printUsage();
            return 1;
        }
        
        std::string urlsFile = argv[2];
        CrawlOptions options;
        
        // Parse options
        for (int i = 3; i < argc; i += 2) {
            if (i + 1 >= argc) break;
            
            if (strcmp(argv[i], "--depth") == 0) {
                options.maxDepth = std::atoi(argv[i + 1]);
            } else if (strcmp(argv[i], "--max-pages") == 0) {
                options.maxPages = std::atoi(argv[i + 1]);
            } else if (strcmp(argv[i], "--threads") == 0) {
                options.numThreads = std::atoi(argv[i + 1]);
            }
        }
        
        // Read URLs
        std::vector<std::string> urls = readUrlsFromFile(urlsFile);
        if (urls.empty()) {
            std::cerr << "Error: No URLs found in " << urlsFile << std::endl;
            return 1;
        }
        
        std::cout << "=== Educational Search Engine - Crawl Mode ===\n" << std::endl;
        
        // Create search engine and crawler
        SearchEngineCore engine;
        Crawler crawler(engine.getIndex(), engine.getTrie(), options);
        
        // Start crawling
        crawler.crawl(urls);
        
        // Save index
        std::string indexFile = "index.dat";
        engine.saveIndex(indexFile);
        
        std::cout << "\nIndexing complete!" << std::endl;
        std::cout << "Total pages crawled: " << crawler.getPagesCrawled() << std::endl;
        std::cout << "Index saved to: " << indexFile << std::endl;
        
    } else if (mode == "query") {
        if (argc < 3) {
            std::cerr << "Error: Search query required\n";
            printUsage();
            return 1;
        }
        
        std::string query = argv[2];
        int k = 10;
        
        // Parse options
        for (int i = 3; i < argc; i += 2) {
            if (i + 1 >= argc) break;
            
            if (strcmp(argv[i], "-k") == 0) {
                k = std::atoi(argv[i + 1]);
            }
        }
        
        std::cout << "=== Educational Search Engine - Search Mode ===\n" << std::endl;
        
        // Load index
        SearchEngineCore engine;
        if (!engine.loadIndex("index.dat")) {
            std::cerr << "Error: Could not load index. Run crawl mode first.\n";
            return 1;
        }
        
        std::cout << "Query: \"" << query << "\"\n" << std::endl;
        
        // Perform search
        auto results = engine.search(query, k);
        
        if (results.empty()) {
            std::cout << "No results found.\n";
        } else {
            std::cout << "Top " << results.size() << " results:\n" << std::endl;
            
            for (size_t i = 0; i < results.size(); ++i) {
                std::cout << (i + 1) << ". " << results[i].url << std::endl;
                std::cout << "   Score: " << results[i].score << std::endl;
                std::cout << std::endl;
            }
        }
        
    } else if (mode == "autocomplete") {
        if (argc < 3) {
            std::cerr << "Error: Prefix required\n";
            printUsage();
            return 1;
        }
        
        std::string prefix = argv[2];
        int k = 5;
        
        // Parse options
        for (int i = 3; i < argc; i += 2) {
            if (i + 1 >= argc) break;
            
            if (strcmp(argv[i], "-k") == 0) {
                k = std::atoi(argv[i + 1]);
            }
        }
        
        std::cout << "=== Educational Search Engine - Autocomplete ===\n" << std::endl;
        
        // Load index
        SearchEngineCore engine;
        if (!engine.loadIndex("index.dat")) {
            std::cerr << "Error: Could not load index. Run crawl mode first.\n";
            return 1;
        }
        
        std::cout << "Prefix: \"" << prefix << "\"\n" << std::endl;
        
        // Get suggestions
        auto suggestions = engine.autocomplete(prefix, k);
        
        if (suggestions.empty()) {
            std::cout << "No suggestions found.\n";
        } else {
            std::cout << "Suggestions:\n" << std::endl;
            
            for (const auto& [term, freq] : suggestions) {
                std::cout << "  " << term << " (frequency: " << freq << ")" << std::endl;
            }
        }
        
    } else {
        std::cerr << "Error: Unknown mode '" << mode << "'\n";
        printUsage();
        return 1;
    }
    
    return 0;
}
