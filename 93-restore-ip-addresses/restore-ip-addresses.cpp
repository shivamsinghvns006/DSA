#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> result;
        if (s.length() < 4 || s.length() > 12) {
            return result;
        }
        vector<string> segments;
        backtrack(s, 0, segments, result);
        return result;
    }

private:
    void backtrack(const string& s, int start, vector<string>& segments, vector<string>& result) {
        if (segments.size() == 4) {
            if (start == s.length()) {
                result.push_back(segments[0] + "." + segments[1] + "." + segments[2] + "." + segments[3]);
            }
            return;
        }

        for (int len = 1; len <= 3 && start + len <= s.length(); len++) {
            string part = s.substr(start, len);
            if (isValid(part)) {
                segments.push_back(part);
                backtrack(s, start + len, segments, result);
                segments.pop_back();
            }
        }
    }

    bool isValid(const string& part) {
        if (part.length() > 1 && part[0] == '0') {
            return false;
        }
        int val = stoi(part);
        return val >= 0 && val <= 255;
    }
};