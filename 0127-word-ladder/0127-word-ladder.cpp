#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) {
            return 0;
        }

        queue<string> q;
        q.push(beginWord);
        dict.erase(beginWord);

        int length = 1;

        while (!q.empty()) {
            int levelSize = q.size();

            for (int i = 0; i < levelSize; ++i) {
                string word = q.front();
                q.pop();

                if (word == endWord) {
                    return length;
                }

                for (char& ch : word) {
                    char original = ch;

                    for (char c = 'a'; c <= 'z'; ++c) {
                        if (c == original) {
                            continue;
                        }
                        ch = c;

                        if (dict.erase(word)) {
                            q.push(word);
                        }
                    }

                    ch = original;
                }
            }

            ++length;
        }

        return 0;
    }
};
