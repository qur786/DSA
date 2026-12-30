class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> charCount;
        int size = s.size();
        string answer(size, ' ');
        int maxFreq = 0;
        for (char c : s)
            maxFreq = max(maxFreq, ++charCount[c]);
        if (maxFreq * 2 > size + 1)
            return "";

        char maxFreqVal;
        for (auto& [ch, count] : charCount)
            if (count == maxFreq) {
                maxFreqVal = ch;
                break;
            }

        int i = 0;
        while (i < size && charCount[maxFreqVal] > 0) {
            answer[i] = maxFreqVal;
            charCount[maxFreqVal] -= 1;
            i += 2;
            if (i >= size)
                i = 1;
        }

        for (auto [ch, count] : charCount) {
            while (ch != maxFreqVal && i < size && charCount[ch] > 0) {
                answer[i] = ch;
                charCount[ch] -= 1;
                i += 2;
                if (i >= size)
                    i = 1;
            }
        }

        return answer;
    }
};