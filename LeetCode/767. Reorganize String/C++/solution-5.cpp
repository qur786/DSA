class Solution {
private:
    void place(char c, int& count, int size, int& index, string& result) {
        while (count > 0) {
            result[index] = c;
            index += 2;

            if (index >= size)
                index = 1;

            count -= 1;
        }
    }

public:
    string reorganizeString(string s) {
        int size = s.size();
        unordered_map<char, int> charCount;
        int maxFreq = 0;

        for (char c : s)
            maxFreq = max(maxFreq, ++charCount[c]);

        if (maxFreq > (size + 1) / 2)
            return "";

        auto maxEl = max_element(
            charCount.begin(), charCount.end(),
            [](const auto a, const auto b) { return a.second < b.second; });

        int index = 0;
        string result(size, ' ');

        place(maxEl->first, maxEl->second, size, index, result);
        for (auto it = charCount.begin(); it != charCount.end(); it++) {
            if (it != maxEl)
                place(it->first, it->second, size, index, result);
        }

        return result;
    }
};