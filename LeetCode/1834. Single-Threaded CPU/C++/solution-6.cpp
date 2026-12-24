class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        int size = tasks.size();
        vector<int> answer(size);
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return tasks[a][0] < tasks[b][0]; });
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        long long t = 0;
        int j = 0;
        for (int i = 0; i < size; i++) {
            t = pq.empty() ? max(t, (long long)tasks[indices[j]][0]) : t;
            while (j < size && t >= tasks[indices[j]][0]) {
                pq.emplace(tasks[indices[j]][1], indices[j]);
                j += 1;
            }

            auto [processTime, idx] = pq.top();
            pq.pop();
            t += processTime;
            answer[i] = idx;
        }

        return answer;
    }
};