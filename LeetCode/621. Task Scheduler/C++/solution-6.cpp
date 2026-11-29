class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        int size = tasks.size();
        int t = 0;
        unordered_map<char, int> taskCount;

        for (char c : tasks)
            taskCount[c]++;

        priority_queue<pair<int, char>> available;
        priority_queue<pair<int, char>, vector<pair<int, char>>, greater<>>
            processing;

        for (const auto& [task, count] : taskCount)
            available.emplace(count, task);

        while (!processing.empty() || !available.empty()) {
            t = available.empty() ? processing.top().first : t + 1;

            while (processing.size() && processing.top().first <= t) {
                const auto [time, task] = processing.top();
                available.emplace(taskCount[task], task);
                processing.pop();
            }

            const auto [count, task] = available.top();
            available.pop();
            taskCount[task]--;
            if (taskCount[task] > 0)
                processing.emplace(t + n + 1, task);
        }

        return t;
    }
};