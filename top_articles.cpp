#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Structure to store article info
struct Article {
    std::string name;
    int comments;
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* response) {
    size_t totalSize = size * nmemb;
    response->append((char*)contents, totalSize);
    return totalSize;
}

std::string fetchURL(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string response;
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
        
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            std::cerr << "curl error: " << curl_easy_strerror(res) << std::endl;
        }
        curl_easy_cleanup(curl);
    }
    
    return response;
}

// Main function to get top articles
std::vector<std::string> topArticles(int limit) {
    std::vector<Article> allArticles;
    int currentPage = 1;
    int totalPages = 1;
    
    while (currentPage <= totalPages) {
        std::string url = "https://jsonmock.hackerrank.com/api/articles?page=" 
                         + std::to_string(currentPage);
        
        std::string response = fetchURL(url);
        if (response.empty()) {
            break;
        }
        
        try {
            json data = json::parse(response);
            
            if (currentPage == 1) {
                totalPages = data["total_pages"];
            }
            
            for (const auto& article : data["data"]) {
                std::string articleName;
                
                if (!article["title"].is_null() && 
                    !article["title"].get<std::string>().empty()) {
                    articleName = article["title"];
                }
                else if (!article["story_title"].is_null() && 
                         !article["story_title"].get<std::string>().empty()) {
                    articleName = article["story_title"];
                }
                else {
                    continue; 
                }
                
                int commentCount = 0;
                if (!article["num_comments"].is_null()) {
                    commentCount = article["num_comments"];
                }
                
                allArticles.push_back({articleName, commentCount});
            }
        }
        catch (const std::exception& e) {
            std::cerr << "JSON parse error: " << e.what() << std::endl;
        }
        
        currentPage++;
    }
    
    // Sort articles
    std::sort(allArticles.begin(), allArticles.end(), 
        [](const Article& a, const Article& b) {
            if (a.comments != b.comments) {
                return a.comments > b.comments;
            }
            return a.name > b.name; 
        });
    
    std::vector<std::string> result;
    for (int i = 0; i < std::min(limit, (int)allArticles.size()); i++) {
        result.push_back(allArticles[i].name);
    }
    
    return result;
}

int main() {
    int limit = 2;
    std::vector<std::string> top = topArticles(limit);
    
    std::cout << "Top " << limit << " articles:\n";
    for (const auto& name : top) {
        std::cout << name << std::endl;
    }
    
    return 0;
}