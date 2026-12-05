class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        priority_queue<pair<char, int>> pq;
        unordered_map<char, int> charCount;
        int size = s.size();
        string result;
        result.reserve(size);
        for (char c : s)
            charCount[c]++;

        for (auto p1 : charCount)
            pq.push(p1);

        while (!pq.empty()) {
            auto [ch, count] = pq.top();
            pq.pop();

            int limit = min(count, repeatLimit);
            count -= limit;

            result.append(limit, ch);

            if (pq.empty())
                break;
            if (count == 0)
                continue;

            auto [ch2, count2] = pq.top();
            pq.pop();
            result.push_back(ch2);
            count2--;
            if (count2 > 0)
                pq.emplace(ch2, count2);
            if (count > 0)
                pq.emplace(ch, count);
        }

        return result;
    }
};