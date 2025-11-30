# Educational Search Engine in C++

A comprehensive search engine implementation featuring concurrent web crawling, inverted indexing, Trie-based autocomplete, and TF-IDF ranking. Built for educational purposes to demonstrate advanced data structures and algorithms.

## Features

- **Concurrent Crawler**: Multi-threaded crawling with configurable depth and page limits
- **Inverted Index**: Efficient term-to-document mapping with binary serialization
- **Trie Autocomplete**: Fast prefix-based term suggestions
- **TF-IDF Ranking**: Relevance-based document scoring
- **Min-Heap Top-K**: O(n log k) result retrieval
- **Thread-Safe**: Mutex-protected concurrent operations

## Architecture

### Core Modules

- **Utils** (`utils.h/cpp`): Text tokenization, HTML parsing, URL handling
- **Inverted Index** (`inverted_index.h/cpp`): Term posting lists with document metadata
- **Trie** (`trie.h/cpp`): Vocabulary storage with autocomplete
- **Crawler** (`crawler.h/cpp`): Concurrent page fetching and indexing
- **Search Engine** (`search_engine.h/cpp`): TF-IDF scoring and query processing
- **Main** (`main.cpp`): CLI interface with crawl, query, and autocomplete modes

## Requirements

- **Compiler**: g++ or clang++ with C++17 support
- **OS**: macOS, Linux (tested on macOS)
- **Dependencies**: Standard library only (pthread for threading)

## Building

```bash
# Clean and build
make clean
make all

# Run tests
make test
```

## Usage

### 1. Crawling and Indexing

```bash
./search_engine crawl urls.txt [options]

Options:
  --depth <n>       Maximum crawl depth (default: 2)
  --max-pages <n>   Maximum pages to crawl (default: 100)
  --threads <n>     Number of worker threads (default: 4)

Example:
./search_engine crawl urls.txt --depth 2 --max-pages 20
```

This creates `index.dat` containing the serialized inverted index.

### 2. Searching

```bash
./search_engine query "<search terms>" [options]

Options:
  -k <n>            Number of results to return (default: 10)

Example:
./search_engine query "algorithm" -k 5
```

Returns ranked documents with TF-IDF scores.

### 3. Autocomplete

```bash
./search_engine autocomplete "<prefix>" [options]

Options:
  -k <n>            Number of suggestions to return (default: 5)

Example:
./search_engine autocomplete "alg" -k 5
```

Returns term suggestions ordered by frequency.

## File Structure

```
search_engine/
├── include/              # Header files
│   ├── crawler.h
│   ├── inverted_index.h
│   ├── search_engine.h
│   ├── trie.h
│   └── utils.h
├── src/                  # Implementation files
│   ├── crawler.cpp
│   ├── inverted_index.cpp
│   ├── main.cpp
│   ├── search_engine.cpp
│   ├── trie.cpp
│   └── utils.cpp
├── test_data/            # Test HTML documents
│   ├── doc1.html
│   ├── doc2.html
│   ├── doc3.html
│   ├── doc4.html
│   └── doc5.html
├── Makefile              # Build system
├── urls.txt              # Seed URLs for crawling
└── README.md             # This file
```

## URL Format

The `urls.txt` file should contain one URL per line:

```
file:///absolute/path/to/doc1.html
file:///absolute/path/to/doc2.html
```

For HTTP(S) support, libcurl integration would be required (currently supports `file://` URLs).

## Complexity Analysis

### Inverted Index
- **Insertion**: O(1) average per term occurrence
- **Search**: O(m) where m = number of postings for a term
- **Space**: O(V × D) where V = vocabulary size, D = average documents per term

### Trie
- **Insertion**: O(L) where L = term length
- **Autocomplete**: O(L + K) where K = number of nodes in subtree
- **Space**: O(V × L̄) where L̄ = average term length

### Search (TF-IDF)
- **Query Processing**: O(Q × D) where Q = query terms, D = matching documents
- **Top-K Retrieval**: O(N log k) where N = total matching documents, k = result count

### Crawler
- **Concurrent Crawling**: O(P/T) where P = pages, T = threads
- **URL Deduplication**: O(1) average with hash set

## Implementation Highlights

1. **Thread Safety**: All shared data structures protected with `std::mutex`
2. **Binary Serialization**: Efficient disk persistence with custom format
3. **Min-Heap Top-K**: Memory-efficient result ranking
4. **HTML Parsing**: Basic tag removal and link extraction
5. **Concurrent Queue**: Thread-safe URL queue for crawler workers

## Testing

The project includes 5 test HTML documents covering:
- Data structures and algorithms
- Binary search trees
- Graph algorithms
- Dynamic programming
- Hash tables

Each document contains cross-references for link crawling tests.

## Example Output

```bash
$ ./search_engine crawl urls.txt --depth 2 --max-pages 20
Starting crawl with 5 seed URLs
[1/20] Crawled: file://.../doc1.html
[2/20] Crawled: file://.../doc2.html
...
Total pages crawled: 5
Index saved to: index.dat

$ ./search_engine query "algorithm" -k 5
Top 3 results:

1. file://.../doc3.html
   Score: 0.0182438

2. file://.../doc1.html
   Score: 0.017861

3. file://.../doc4.html
   Score: 0.0035474
```

## Limitations

- HTTP(S) crawling requires libcurl (currently supports file:// only)
- Basic HTML parsing (no JavaScript execution)
- No robots.txt support in current version
- No stemming or stopword filtering (can be added as extras)

## Future Enhancements

- Porter stemmer for term normalization
- Stopwords list filtering
- robots.txt parser and respect
- B+Tree for posting lists
- Posting list compression with skip pointers
- HTTP(S) support via libcurl

## Author

Omar Vite - Educational project for Algorithms and Data Structures course

## License

Academic use only
