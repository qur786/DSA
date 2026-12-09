class Solution {
public:
    string longestDiverseString(int a, int b, int c) {
        priority_queue<pair<int, char>> pq;
        string answer;
        if (a > 0)
            pq.emplace(a, 'a');
        if (b > 0)
            pq.emplace(b, 'b');
        if (c > 0)
            pq.emplace(c, 'c');

        pair<int, char> previous = {0, '\0'};

        while (!pq.empty()) {
            auto [count, ch] = pq.top();
            pq.pop();
            int n = answer.size();

            if (n >= 2 && answer[n - 1] == ch && answer[n - 2] == ch) {
                if (pq.empty())
                    break;
                auto [count2, ch2] = pq.top();
                pq.pop();
                answer.push_back(ch2);
                count2 -= 1;
                if (count2 > 0)
                    pq.emplace(count2, ch2);
                pq.emplace(count, ch);
            } else {
                int limit = min(2, count);
                answer.append(limit, ch);
                count -= limit;
                if (count > 0)
                    pq.emplace(count, ch);
            }
        }

        return answer;
    }
};