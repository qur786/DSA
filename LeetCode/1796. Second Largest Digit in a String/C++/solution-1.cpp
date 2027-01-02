class Solution {
public:
    int secondHighest(string s) {
        int maxElement = -1;
        int secondMaxElement = -1;
        for (char c : s)
            if (c >= '0' && c <= '9') {
                int val = c - '0';
                if (maxElement < val) {
                    secondMaxElement = max(maxElement, secondMaxElement);
                    maxElement = val;
                }
                if (val < maxElement && val > secondMaxElement)
                    secondMaxElement = val;
            }

        return secondMaxElement;
    }
};