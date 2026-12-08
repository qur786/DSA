class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());
        priority_queue<int, vector<int>, greater<>> pq;
        int d = 0;
        int size = events.size();
        int i = 0;
        int ans = 0;

        while (i < size || !pq.empty()) {
            d = pq.empty() ? max(events[i][0], d) : d + 1;

            while (i < size && events[i][0] <= d) {
                pq.push(events[i][1]);
                i++;
            }
            while (!pq.empty() && pq.top() < d) {
                pq.pop();
            }

            if (!pq.empty()) {
                ans += 1;
                pq.pop();
            }
        }

        return ans;
    }
};