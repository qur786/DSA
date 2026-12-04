class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        int size = events.size();
        long long t = 0;
        sort(events.begin(), events.end());
        priority_queue<int, vector<int>, greater<>> pq;
        int count = 0;

        int i = 0;
        while (i < size || !pq.empty()) {
            t = pq.empty() ? events[i][0] : t + 1;

            while (i < size && events[i][0] <= t) {
                pq.push(events[i][1]);
                i += 1;
            }
            while (!pq.empty() && pq.top() < t)
                pq.pop();

            if (!pq.empty()) {
                count++;
                pq.pop();
            }
        }

        return count;
    }
};