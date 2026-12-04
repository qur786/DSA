class Solution {
public:
    string reorganizeString(string s) {
        int size = s.size();
        string answer;
        answer.reserve(size);
        unordered_map<char, int> charCount;
        int maxFreq = 0;

        for (char c : s)
            maxFreq = max(maxFreq, ++charCount[c]);

        if (maxFreq > (size + 1) / 2)
            return "";

        pair<int, char> previous = {0, '\0'};
        priority_queue<pair<int, char>> pq;

        for (auto [ch, count] : charCount)
            pq.emplace(count, ch);

        while (!pq.empty()) {
            auto [count, ch] = pq.top();
            pq.pop();
            answer.push_back(ch);
            count--;
            if (previous.first > 0)
                pq.push(previous);
            previous = {count, ch};
        }

        return answer;
    }
};