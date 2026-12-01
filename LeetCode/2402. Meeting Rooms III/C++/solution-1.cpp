class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        long long t = 0;
        vector<int> usedCount(n, 0);
        int maxUsed = 0;
        int meetingsCount = meetings.size();
        sort(meetings.begin(), meetings.end());
        priority_queue<int, vector<int>, greater<>> available;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<>>
            occupied;
        int availableIndex = 0;

        for (int i = 0; i < meetingsCount; i++) {
            t = occupied.size() == n
                    ? max(static_cast<long long>(meetings[i][0]),
                          occupied.top().first)
                    : max(static_cast<long long>(meetings[i][0]), t);

            while (!occupied.empty() && occupied.top().first <= t) {
                available.push(occupied.top().second);
                occupied.pop();
            }
            int room = 0;
            if (!available.empty()) {
                room = available.top();
                available.pop();
            } else
                room = availableIndex++;

            occupied.emplace(t + (meetings[i][1] - meetings[i][0]), room);
            maxUsed = max(++usedCount[room], maxUsed);
        }

        for (int i = 0; i < n; i++)
            if (usedCount[i] == maxUsed)
                return i;

        return n - 1;
    }
};