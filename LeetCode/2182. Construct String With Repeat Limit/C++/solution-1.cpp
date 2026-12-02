class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        string answer;
        priority_queue<char> pq;
        unordered_map<char, int> charCount;

        for (char c : s)
            charCount[c]++;

        for (auto [ch, count] : charCount)
            pq.push(ch);

        while (!pq.empty()) {
            char ch = pq.top();
            pq.pop();
            int limit = min(repeatLimit, charCount[ch]);
            charCount[ch] -= limit;
            answer.append(limit, ch);
            if (charCount[ch]) {
                if (pq.empty())
                    break;
                char sep = pq.top();
                pq.pop();
                answer.push_back(sep);
                if (--charCount[sep])
                    pq.push(sep);
                pq.push(ch);
            }
        }

        return answer;
    }
};