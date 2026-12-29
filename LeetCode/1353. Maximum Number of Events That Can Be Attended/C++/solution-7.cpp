class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());
        priority_queue<int, vector<int>, greater<>> pq;
        int maxEvents = 0;
        int day = 0;
        int i = 0;
        int size = events.size();
        while (i < size || !pq.empty()) {
            day = pq.empty() ? max(day, events[i][0]) : day + 1;
            while (i < size && day >= events[i][0]) {
                pq.push(events[i][1]);
                i += 1;
            }
            while (!pq.empty() && pq.top() < day) {
                pq.pop();
            }

            if (!pq.empty()) {
                maxEvents += 1;
                pq.pop();
            }
        }

        return maxEvents;
    }
};