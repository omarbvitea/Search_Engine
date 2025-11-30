#include "utils.h"
#include <sstream>
#include <regex>
#include <fstream>

namespace SearchEngine {

std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string word;
    
    for (char c : text) {
        if (std::isalnum(c)) {
            word += std::tolower(c);
        } else if (!word.empty()) {
            tokens.push_back(word);
            word.clear();
        }
    }
    
    if (!word.empty()) {
        tokens.push_back(word);
    }
    
    return tokens;
}

std::string normalize(const std::string& text) {
    std::string result;
    for (char c : text) {
        result += std::tolower(c);
    }
    return result;
}

std::string removeHtmlTags(const std::string& html) {
    std::string text;
    bool inTag = false;
    bool inScript = false;
    bool inStyle = false;
    
    for (size_t i = 0; i < html.length(); ++i) {
        if (html[i] == '<') {
            inTag = true;
            // Check for script or style tags
            if (i + 7 < html.length() && html.substr(i, 7) == "<script") {
                inScript = true;
            } else if (i + 6 < html.length() && html.substr(i, 6) == "<style") {
                inStyle = true;
            } else if (i + 9 < html.length() && html.substr(i, 9) == "</script>") {
                inScript = false;
            } else if (i + 8 < html.length() && html.substr(i, 8) == "</style>") {
                inStyle = false;
            }
        } else if (html[i] == '>') {
            inTag = false;
        } else if (!inTag && !inScript && !inStyle) {
            text += html[i];
        }
    }
    
    // Decode basic HTML entities
    std::string result;
    for (size_t i = 0; i < text.length(); ++i) {
        if (text[i] == '&') {
            if (text.substr(i, 4) == "&lt;") {
                result += '<';
                i += 3;
            } else if (text.substr(i, 4) == "&gt;") {
                result += '>';
                i += 3;
            } else if (text.substr(i, 5) == "&amp;") {
                result += '&';
                i += 4;
            } else if (text.substr(i, 6) == "&nbsp;") {
                result += ' ';
                i += 5;
            } else {
                result += text[i];
            }
        } else {
            result += text[i];
        }
    }
    
    return result;
}

std::vector<std::string> extractLinks(const std::string& html, const std::string& baseUrl) {
    std::vector<std::string> links;
    std::regex linkRegex(R"(href\s*=\s*[\"']([^\"']+)[\"'])", std::regex::icase);
    
    auto words_begin = std::sregex_iterator(html.begin(), html.end(), linkRegex);
    auto words_end = std::sregex_iterator();
    
    for (std::sregex_iterator i = words_begin; i != words_end; ++i) {
        std::smatch match = *i;
        std::string link = match[1].str();
        
        // Handle relative URLs (basic implementation)
        if (!link.empty() && link[0] == '/') {
            // Extract base from baseUrl
            size_t pos = baseUrl.find("://");
            if (pos != std::string::npos) {
                size_t slashPos = baseUrl.find('/', pos + 3);
                if (slashPos != std::string::npos) {
                    link = baseUrl.substr(0, slashPos) + link;
                } else {
                    link = baseUrl + link;
                }
            }
        } else if (link.find("://") == std::string::npos && !link.empty() && link[0] != '#') {
            // Relative path
            size_t lastSlash = baseUrl.rfind('/');
            if (lastSlash != std::string::npos) {
                link = baseUrl.substr(0, lastSlash + 1) + link;
            }
        }
        
        if (isValidUrl(link)) {
            links.push_back(normalizeUrl(link));
        }
    }
    
    return links;
}

bool isValidUrl(const std::string& url) {
    if (url.empty()) return false;
    if (url.find("http://") == 0 || url.find("https://") == 0 || url.find("file://") == 0) {
        return true;
    }
    return false;
}

std::string normalizeUrl(const std::string& url) {
    std::string normalized = url;
    
    // Remove fragment
    size_t hashPos = normalized.find('#');
    if (hashPos != std::string::npos) {
        normalized = normalized.substr(0, hashPos);
    }
    
    // Remove trailing slash
    if (!normalized.empty() && normalized.back() == '/') {
        normalized.pop_back();
    }
    
    return normalized;
}

bool isFileUrl(const std::string& url) {
    return url.find("file://") == 0;
}

std::string urlToFilePath(const std::string& url) {
    if (url.find("file://") == 0) {
        return url.substr(7); // Remove "file://"
    }
    return url;
}

} // namespace SearchEngine
