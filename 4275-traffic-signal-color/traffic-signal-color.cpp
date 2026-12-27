class Solution {
public:
    string trafficSignal(int timer) {
      return timer == 0 ? "Green" : timer == 30 ? "Orange" : static_cast<unsigned>(timer - 31) < 60u ? "Red" : "Invalid";
    }
};