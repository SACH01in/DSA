class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;
        if (s.empty() || words.empty()) return ans;

        int k = static_cast<int>(words.size());
        int len = static_cast<int>(words[0].size());
        int total = k * len;
        int n = static_cast<int>(s.size());
        if (n < total) return ans;

        unordered_map<string_view, int> id_map;
        id_map.reserve(words.size() * 2);
        vector<int> need;
        need.reserve(words.size());

        for (const string& w : words) {
            auto [it, inserted] = id_map.emplace(w, static_cast<int>(need.size()));
            if (inserted) {
                need.push_back(1);
            } else {
                ++need[it->second];
            }
        }

        int uniq = static_cast<int>(need.size());
        string_view sv(s);

        vector<int> ids(n / len + 1);
        vector<int> window(uniq, 0);
        vector<int> stamp(uniq, 0);
        int cur_stamp = 0;

        for (int offset = 0; offset < len; ++offset) {
            int m = (n - offset) / len;
            if (m < k) continue;

            for (int i = 0; i < m; ++i) {
                auto it = id_map.find(sv.substr(offset + i * len, len));
                ids[i] = (it == id_map.end()) ? -1 : it->second;
            }

            ++cur_stamp;
            int formed = 0;
            int left = 0;

            for (int right = 0; right < m; ++right) {
                int id = ids[right];
                if (id == -1) {
                    ++cur_stamp;
                    formed = 0;
                    left = right + 1;
                    continue;
                }

                if (stamp[id] != cur_stamp) {
                    stamp[id] = cur_stamp;
                    window[id] = 0;
                }

                int cnt = ++window[id];
                int req = need[id];
                if (cnt == req) {
                    ++formed;
                } else if (cnt == req + 1) {
                    --formed;
                }

                if (right - left + 1 > k) {
                    int rem = ids[left];
                    if (stamp[rem] != cur_stamp) {
                        stamp[rem] = cur_stamp;
                        window[rem] = 0;
                    }
                    int rcnt = --window[rem];
                    int rreq = need[rem];
                    if (rcnt == rreq) {
                        ++formed;
                    } else if (rcnt == rreq - 1) {
                        --formed;
                    }
                    ++left;
                }

                if (right - left + 1 == k && formed == uniq) {
                    ans.push_back(offset + left * len);
                }
            }
        }

        return ans;
    }
};