class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals,
                            vector<int>& queries) {
        int size = queries.size();
        vector<int> answer(size);
        
        sort(intervals.begin(), intervals.end());
        vector<int> indices(size, 0);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return queries[a] < queries[b]; });

        // gap, start, end
        priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> pq;
        int intervalIndex = 0;
        int intervalSize = intervals.size();

        for (int i = 0; i < size; i++) {
            int q = queries[indices[i]];
            while (intervalIndex < intervalSize &&
                   intervals[intervalIndex][0] <= q) {
                int start = intervals[intervalIndex][0];
                int end = intervals[intervalIndex][1];
                int gap = end - start + 1;
                pq.push({gap, start, end});
                intervalIndex += 1;
            }

            while (!pq.empty() && q > pq.top()[2])
                pq.pop();

            answer[indices[i]] = pq.empty() ? -1 : pq.top()[0];
        }
        return answer;
    }
};