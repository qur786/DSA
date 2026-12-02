class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> charCount;
        int maxCount = 0;

        for (char c : s)
            maxCount = max(maxCount, ++charCount[c]);

        if (maxCount > (s.size() + 1) / 2)
            return "";

        priority_queue<pair<int, char>> pq;

        for (const auto& [ch, count] : charCount)
            pq.emplace(count, ch);

        char lastChar = '#';
        string answer;

        while (!pq.empty()) {
            auto [count, ch] = pq.top();
            pq.pop();
            answer.push_back(ch);
            charCount[ch]--;
            if (charCount[lastChar] != 0)
                pq.emplace(charCount[lastChar], lastChar);
            lastChar = ch;
        }

        return answer.size() == s.size() ? answer : "";
    }
};