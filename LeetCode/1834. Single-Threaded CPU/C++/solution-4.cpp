class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        long long t = 0;
        int size = tasks.size();
        vector<int> answer;
        answer.reserve(size);
        vector<int> indices(size);

        int availableIndex = 0;
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return tasks[a][0] < tasks[b][0]; });

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

        while (availableIndex < size || !pq.empty()) {
            if (pq.empty())
                t = max(t, static_cast<long long>(
                               tasks[indices[availableIndex]][0]));

            while (availableIndex < size &&
                   tasks[indices[availableIndex]][0] <= t) {
                pq.emplace(tasks[indices[availableIndex]][1],
                           indices[availableIndex]);
                availableIndex += 1;
            }

            auto [pt, idx] = pq.top();
            t += pt;
            pq.pop();
            answer.push_back(idx);
        }

        return answer;
    }
};