class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals,
                            vector<int>& queries) {
        int intervalCount = intervals.size(), queryCount = queries.size();
        vector<int> answer(queryCount, -1);
        sort(intervals.begin(), intervals.end());
        vector<int> indices(queryCount);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return queries[a] < queries[b]; });

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        int j = 0;
        for (int i = 0; i < queryCount; i++) {
            int val = queries[indices[i]];
            while (j < intervalCount && intervals[j][0] <= val) {
                pq.emplace(intervals[j][1] - intervals[j][0] + 1,
                           intervals[j][1]);
                j += 1;
            }
            while (!pq.empty() && pq.top().second < val)
                pq.pop();

            if (!pq.empty())
                answer[indices[i]] = pq.top().first;
        }

        return answer;
    }
};