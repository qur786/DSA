class Solution {
public:
    string longestDiverseString(int a, int b, int c) {
        priority_queue<pair<int, char>> pq;

        if (a > 0)
            pq.emplace(a, 'a');
        if (b > 0)
            pq.emplace(b, 'b');
        if (c > 0)
            pq.emplace(c, 'c');

        string result;

        while (!pq.empty()) {
            int n = result.size();
            auto [count, c] = pq.top();
            pq.pop();

            if (n >= 2 && result[n - 1] == c && result[n - 2] == c) {
                if (pq.empty())
                    break;
                auto [count2, c2] = pq.top();
                pq.pop();
                result.push_back(c2);
                count2--;
                if (count2 > 0)
                    pq.emplace(count2, c2);
                pq.emplace(count, c);
            } else {
                result.push_back(c);
                count--;
                if (count > 0)
                    pq.emplace(count, c);
            }
        }

        return result;
    }
};