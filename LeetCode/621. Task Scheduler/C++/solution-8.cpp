class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        int t = 0;
        int size = tasks.size();
        unordered_map<char, int> taskCount;
        queue<pair<char, int>> q;
        priority_queue<pair<int, char>> pq;

        for (char c : tasks)
            taskCount[c]++;

        for (const auto [ch, count] : taskCount)
            pq.emplace(count, ch);

        while (!pq.empty() || !q.empty()) {
            t = pq.empty() ? q.front().second : t + 1;

            while (!q.empty() && q.front().second <= t) {
                pq.emplace(taskCount[q.front().first], q.front().first);
                q.pop();
            }

            if (!pq.empty()) {
                auto [count, ch] = pq.top();
                pq.pop();

                taskCount[ch]--;

                if (taskCount[ch] > 0)
                    q.emplace(ch, t + n + 1);
            }
        }

        return t;
    }
};