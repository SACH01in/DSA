class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        static const array<string, 10> map = {
            "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
        };
        size_t total = 1;
        for (char d : digits) {
            total *= map[d - '0'].size();
        }
        vector<string> ans;
        ans.reserve(total);
        string cur(digits.size(), '\0');
        auto dfs = [&](auto& self, int idx) -> void {
            if (idx == static_cast<int>(digits.size())) {
                ans.push_back(cur);
                return;
            }
            const string& letters = map[digits[idx] - '0'];
            for (char c : letters) {
                cur[idx] = c;
                self(self, idx + 1);
            }
        };
        dfs(dfs, 0);
        return ans;
    }
};