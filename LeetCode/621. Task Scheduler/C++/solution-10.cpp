class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        int t = 0;
        priority_queue<pair<int, char>> pq;
        queue<tuple<char, int, int>> q;
        unordered_map<char, int> taskCount;

        for (char c : tasks)
            taskCount[c]++;

        for (auto [task, count] : taskCount)
            pq.emplace(count, task);

        while (!pq.empty() || !q.empty()) {
            t = pq.empty() ? max(t, get<1>(q.front())) : t + 1;

            while (!q.empty() && t >= get<1>(q.front())) {
                auto [task, time, count] = q.front();
                q.pop();
                pq.emplace(count, task);
            }

            auto [count, task] = pq.top();
            pq.pop();
            count--;
            if (count > 0)
                q.emplace(task, t + n + 1, count);
        }

        return t;
    }
};