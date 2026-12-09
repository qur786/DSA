class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        priority_queue<pair<char, int>> pq;
        string answer;
        unordered_map<char, int> charCount;

        for (char c : s)
            charCount[c]++;

        for (auto p : charCount)
            pq.push(p);

        while (!pq.empty()) {
            auto [ch, count] = pq.top();
            pq.pop();
            int limit = min(repeatLimit, count);
            count -= limit;
            answer.append(limit, ch);
            if (pq.empty())
                break;
            else if (count > 0) {
                auto [ch2, count2] = pq.top();
                pq.pop();
                count2 -= 1;
                answer.push_back(ch2);
                if (count2 > 0)
                    pq.emplace(ch2, count2);
                pq.emplace(ch, count);
            }
        }

        return answer;
    }
};