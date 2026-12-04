class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals,
                            vector<int>& queries) {
        int intervalCount = intervals.size(), queriesCount = queries.size();
        vector<int> answer(queriesCount, -1);
        vector<int> indices(queriesCount);
        priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> pq;
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return queries[a] < queries[b]; });
        sort(intervals.begin(), intervals.end());

        int j = 0;

        for (int i = 0; i < queriesCount; i++) {
            int val = queries[indices[i]];
            while (j < intervalCount && intervals[j][0] <= val) {
                pq.push({intervals[j][1] - intervals[j][0] + 1, intervals[j][0],
                         intervals[j][1]});
                j += 1;
            }

            while (!pq.empty() && get<2>(pq.top()) < val)
                pq.pop();

            if (!pq.empty())
                answer[indices[i]] = get<0>(pq.top());
        }

        return answer;
    }
};