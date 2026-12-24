class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        int serverCount = servers.size(), taskCount = tasks.size();
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>
            available;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<>>
            processing;
        vector<int> answer(taskCount);
        for (int i = 0; i < serverCount; i++)
            available.emplace(servers[i], i);
        long long t = 0;

        for (int i = 0; i < taskCount; i++) {
            t = available.empty() ? max(processing.top().first, t)
                                  : max((long long)i, t);

            while (!processing.empty() && t >= processing.top().first) {
                auto [time, idx] = processing.top();
                processing.pop();
                available.emplace(servers[idx], idx);
            }

            auto [weight, idx] = available.top();
            available.pop();
            answer[i] = idx;
            processing.emplace(t + tasks[i], idx);
        }

        return answer;
    }
};