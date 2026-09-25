#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>

class TimeMap {
private:
    
    std::unordered_map<std::string, std::vector<std::pair<int, std::string>>> timeRegistry;

public:
    TimeMap() {
    }
    
    void set(std::string key, std::string value, int timestamp) {
        timeRegistry[key].push_back({timestamp, value});
    }
    
    std::string get(std::string key, int timestamp) {
        if (timeRegistry.find(key) == timeRegistry.end()) {
            return "";
        }
        
        const auto& targetVector = timeRegistry[key];
        
        auto it = std::upper_bound(
            targetVector.begin(), 
            targetVector.end(), 
            std::make_pair(timestamp, std::string("")),
            [](const std::pair<int, std::string>& a, const std::pair<int, std::string>& b) {
                return a.first < b.first;
            }
        );
        
        if (it == targetVector.begin()) {
            return "";
        }
        
        return std::prev(it)->second;
    }
};


