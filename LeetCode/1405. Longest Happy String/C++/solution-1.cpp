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

        string answer;

        while (!pq.empty()) {
            auto [count1, ch1] = pq.top();
            pq.pop();

            int n = answer.size();

            if (n >= 2 && answer[n - 1] == ch1 && answer[n - 2] == ch1) {
                if (pq.empty())
                    break;

                auto [count2, ch2] = pq.top();
                pq.pop();

                answer.push_back(ch2);
                if (--count2 > 0)
                    pq.emplace(count2, ch2);
                pq.emplace(count1, ch1);
            } else {
                answer.push_back(ch1);
                if (--count1 > 0)
                    pq.emplace(count1, ch1);
            }
        }

        return answer;
    }
};