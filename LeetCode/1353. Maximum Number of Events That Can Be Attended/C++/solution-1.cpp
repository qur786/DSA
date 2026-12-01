class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        int size = events.size();
        long long d = 0;

        sort(events.begin(), events.end());
        int eventIndex = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        int totalEvents = 0;

        while (eventIndex < size || !pq.empty()) {
            d = pq.empty() ? events[eventIndex][0] : d + 1;

            while (eventIndex < size && events[eventIndex][0] <= d) {
                pq.emplace(events[eventIndex][1], eventIndex);
                eventIndex += 1;
            }

            while (!pq.empty() && pq.top().first < d) {
                pq.pop();
            }

            if (!pq.empty()) {
                auto [endTime, idx] = pq.top();
                pq.pop();
                if (endTime >= d)
                    totalEvents += 1;
            }
        }

        return totalEvents;
    }
};