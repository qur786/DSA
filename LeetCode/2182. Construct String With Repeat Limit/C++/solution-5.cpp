class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        int size = s.size();
        priority_queue<pair<char, int>> pq;
        unordered_map<char, int> charCount;
        for (char c : s)
            charCount[c]++;
        string answer;
        answer.reserve(size);
        for (auto p : charCount)
            pq.push(p);

        while (!pq.empty()) {
            auto [ch, count] = pq.top();
            pq.pop();
            int limit = min(count, repeatLimit);
            answer.append(limit, ch);
            count -= limit;

            if (!pq.empty() && count > 0) {
                auto [ch2, count2] = pq.top();
                pq.pop();
                answer.push_back(ch2);
                count2 -= 1;

                pq.emplace(ch, count);
                if (count2 > 0)
                    pq.emplace(ch2, count2);
            }
        }

        return answer;
    }
};