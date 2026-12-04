class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        long long t = 0;
        int size = tasks.size();
        vector<int> answer;
        answer.reserve(size);
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return tasks[a][0] < tasks[b][0]; });

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        int i = 0;

        while (i < size || !pq.empty()) {
            t = pq.empty()
                    ? max(static_cast<long long>(tasks[indices[i]][0]), t)
                    : t;

            while (i < size && tasks[indices[i]][0] <= t) {
                pq.emplace(tasks[indices[i]][1], indices[i]);
                i += 1;
            }

            auto [time, idx] = pq.top();
            pq.pop();
            t += time;

            answer.push_back(idx);
        }
        return answer;
    }
};