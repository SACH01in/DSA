class Solution {
public:
    string trafficSignal(int timer) {
       if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (static_cast<unsigned>(timer - 31) < 60u) return "Red";
        return "Invalid"; 
    }
};