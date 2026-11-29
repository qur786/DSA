class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        long long t = 0;
        int serverCount = servers.size(), taskCount = tasks.size();
        vector<int> answer;
        answer.reserve(taskCount);

        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<>>
            available, processing;

        for (int i = 0; i < serverCount; i++)
            available.emplace(servers[i], i);

        for (int i = 0; i < taskCount; i++) {
            t = available.empty() ? processing.top().first
                                  : max(static_cast<long long>(i), t);

            while (!processing.empty() && processing.top().first <= t) {
                available.emplace(servers[processing.top().second],
                                  processing.top().second);
                processing.pop();
            }

            auto [w, idx] = available.top();
            available.pop();
            answer.push_back(idx);
            processing.emplace(t + tasks[i], idx);
        }

        return answer;
    }
};