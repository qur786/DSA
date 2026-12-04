class Solution {
public:
    string reorganizeString(string s) {
        int size = s.size();
        string answer(size, ' ');
        unordered_map<char, int> charCount;
        int maxFreq = 0;

        for (char c : s)
            maxFreq = max(maxFreq, ++charCount[c]);

        if (maxFreq > (size + 1) / 2)
            return "";

        auto maxElement = max_element(
            charCount.begin(), charCount.end(),
            [](const auto p1, const auto p2) { return p1.second < p2.second; });

        int i = 0;
        while (i < size && maxElement->second > 0) {
            answer[i] = maxElement->first;
            maxElement->second--;
            i += 2;

            if (i >= size)
                i = 1;
        }

        for (auto it = charCount.begin(); it != charCount.end(); it++) {
            if (it == maxElement)
                continue;
            while (i < size && it->second > 0) {
                answer[i] = it->first;
                it->second--;
                i += 2;

                if (i >= size)
                    i = 1;
            }
        }

        return answer;
    }
};