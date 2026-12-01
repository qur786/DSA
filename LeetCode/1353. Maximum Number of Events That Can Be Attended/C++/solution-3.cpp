class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        int size = events.size();
        int d = 0;

        sort(events.begin(), events.end());
        int eventIndex = 0;
        priority_queue<int, vector<int>, greater<>> pq;
        int totalEvents = 0;

        while (eventIndex < size || !pq.empty()) {
            d = pq.empty() ? events[eventIndex][0] : d + 1;

            while (!pq.empty() && pq.top() < d) {
                pq.pop();
            }

            while (eventIndex < size && events[eventIndex][0] <= d) {
                pq.push(events[eventIndex][1]);
                eventIndex += 1;
            }

            if (!pq.empty()) {
                pq.pop();
                totalEvents += 1;
            }
        }

        return totalEvents;
    }
};