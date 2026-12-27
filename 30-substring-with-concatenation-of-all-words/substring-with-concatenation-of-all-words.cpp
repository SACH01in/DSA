class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;
        if (s.empty() || words.empty()) return ans;

        int wordCount = static_cast<int>(words.size());
        int wordLen = static_cast<int>(words[0].size());
        int totalLen = wordCount * wordLen;
        int n = static_cast<int>(s.size());
        if (n < totalLen) return ans;

        unordered_map<string_view, int> target;
        target.reserve(words.size() * 2);
        for (const string& w : words) {
            target[w]++;
        }

        string_view sv(s);
        int required = static_cast<int>(target.size());

        for (int offset = 0; offset < wordLen; ++offset) {
            unordered_map<string_view, int> window;
            window.reserve(words.size() * 2);
            int left = offset;
            int right = offset;
            int formed = 0;

            while (right + wordLen <= n) {
                string_view word = sv.substr(right, wordLen);
                right += wordLen;

                auto it = target.find(word);
                if (it == target.end()) {
                    window.clear();
                    formed = 0;
                    left = right;
                    continue;
                }

                int count = ++window[word];
                if (count == it->second) {
                    ++formed;
                }

                while (window[word] > it->second) {
                    string_view rem = sv.substr(left, wordLen);
                    auto remTarget = target.find(rem);
                    if (remTarget != target.end() && window[rem] == remTarget->second) {
                        --formed;
                    }
                    --window[rem];
                    left += wordLen;
                }

                if (formed == required) {
                    ans.push_back(left);
                    string_view rem = sv.substr(left, wordLen);
                    auto remTarget = target.find(rem);
                    if (remTarget != target.end() && window[rem] == remTarget->second) {
                        --formed;
                    }
                    --window[rem];
                    left += wordLen;
                }
            }
        }

        return ans;
    }
};