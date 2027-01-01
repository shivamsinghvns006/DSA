#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        unordered_map<int, vector<string>> memo;
        return dfs(s, 0, dict, memo);
    }

private:
    vector<string> dfs(const string& s, int start, const unordered_set<string>& dict,
                       unordered_map<int, vector<string>>& memo) {
        if (memo.count(start)) {
            return memo[start];
        }

        vector<string> result;
        if (start == s.length()) {
            result.push_back("");
            return memo[start] = result;
        }

        for (int end = start + 1; end <= s.length(); end++) {
            string word = s.substr(start, end - start);
            if (dict.count(word)) {
                vector<string> subResults = dfs(s, end, dict, memo);
                for (const string& sub : subResults) {
                    result.push_back(sub.empty() ? word : word + " " + sub);
                }
            }
        }

        return memo[start] = result;
    }
};