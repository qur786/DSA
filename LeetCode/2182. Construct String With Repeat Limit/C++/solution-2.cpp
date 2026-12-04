class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        int size = s.size();
        string answer;
        answer.reserve(size);
        unordered_map<char, int> charCount;
        priority_queue<pair<char, int>> pq;
        for (char c : s)
            charCount[c]++;

        for (const auto [ch, count] : charCount)
            pq.emplace(ch, count);

        while (!pq.empty()) {
            auto [ch, count] = pq.top();
            pq.pop();
            int limit = min(count, repeatLimit);
            answer.append(limit, ch);
            count -= limit;
            if (count > 0) {
                if (pq.empty())
                    break;
                auto [ch2, count2] = pq.top();
                pq.pop();
                answer.push_back(ch2);
                count2--;
                if (count2 > 0)
                    pq.emplace(ch2, count2);

                pq.emplace(ch, count);
            }
        }

        return answer;
    }
};