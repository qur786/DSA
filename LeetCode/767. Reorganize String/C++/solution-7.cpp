class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> charCount;
        priority_queue<pair<int, char>> pq;
        int maxFreq = 0;
        int size = s.size();
        for (char c : s)
            maxFreq = max(maxFreq, ++charCount[c]);
        if (maxFreq * 2 > size + 1)
            return "";
        for (auto& [ch, count] : charCount)
            pq.emplace(count, ch);

        string answer;
        pair<int, char> previous = {0, '#'};

        while (!pq.empty()) {
            auto [count, ch] = pq.top();
            count -= 1;
            pq.pop();
            answer.push_back(ch);

            if (previous.first > 0)
                pq.push(previous);
            previous = {count, ch};
        }

        return answer;
    }
};