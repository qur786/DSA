class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals,
                            vector<int>& queries) {
        int queryCount = queries.size(), intervalCount = intervals.size();
        vector<int> indices(queryCount);
        sort(intervals.begin(), intervals.end());
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return queries[a] < queries[b]; });
        vector<int> answer(queryCount, -1);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        int intervalIndex = 0;

        for (int i = 0; i < queryCount; i++) {
            while (intervalIndex < intervalCount &&
                   intervals[intervalIndex][0] <= queries[indices[i]]) {
                pq.emplace(intervals[intervalIndex][1] -
                               intervals[intervalIndex][0] + 1,
                           intervals[intervalIndex][1]);
                intervalIndex += 1;
            }
            while (!pq.empty() && pq.top().second < queries[indices[i]]) {
                pq.pop();
            }

            if (!pq.empty()) {
                answer[indices[i]] = pq.top().first;
            }
        }

        return answer;
    }
};