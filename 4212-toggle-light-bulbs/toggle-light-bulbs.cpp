class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bitset<101> state;
        for (int b : bulbs) {
            state.flip(b);
        }
        vector<int> result;
        result.reserve(100);
        for (int i = 1; i <= 100; ++i) {
            if (state.test(i)) {
                result.push_back(i);
            }
        }
        return result;
    }
};