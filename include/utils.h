#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

namespace SearchEngine {

// Text tokenization and normalization
std::vector<std::string> tokenize(const std::string& text);
std::string normalize(const std::string& text);

// HTML parsing utilities
std::string removeHtmlTags(const std::string& html);
std::vector<std::string> extractLinks(const std::string& html, const std::string& baseUrl);

// URL utilities
bool isValidUrl(const std::string& url);
std::string normalizeUrl(const std::string& url);
bool isFileUrl(const std::string& url);
std::string urlToFilePath(const std::string& url);

} // namespace SearchEngine

#endif // UTILS_H
