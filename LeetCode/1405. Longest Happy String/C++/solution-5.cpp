class Solution {
public:
    string longestDiverseString(int a, int b, int c) {
        string answer;
        answer.reserve(a + b + c);
        unordered_map<char, int> chars;
        if (a > 0)
            chars['a'] = a;
        if (b > 0)
            chars['b'] = b;
        if (c > 0)
            chars['c'] = c;

        pair<int, char> temp = {0, '#'};
        priority_queue<pair<int, char>> pq;
        for (auto [ch, count] : chars)
            pq.emplace(count, ch);

        while (!pq.empty()) {
            int n = answer.size();
            auto [count, ch] = pq.top();
            pq.pop();

            if (n >= 2 && answer[n - 1] == ch && answer[n - 2] == ch) {
                if (!pq.empty()) {
                    auto [count2, ch2] = pq.top();
                    pq.pop();
                    answer.push_back(ch2);
                    count2 -= 1;
                    if (count2 > 0)
                        pq.emplace(count2, ch2);
                } else
                    break;
            } else {
                int limit = min(2, count);
                count -= limit;
                answer.append(limit, ch);
            }
            if (count > 0)
                pq.emplace(count, ch);
        }

        return answer;
    }
};