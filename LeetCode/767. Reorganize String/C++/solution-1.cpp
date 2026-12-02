class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> charCount;

        for (char c : s)
            charCount[c]++;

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
            if (lastChar != '#' && charCount[lastChar] != 0)
                pq.emplace(charCount[lastChar], lastChar);
            lastChar = ch;
        }

        return answer.size() == s.size() ? answer : "";
    }
};