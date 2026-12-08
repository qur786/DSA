class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        int size = meetings.size();
        sort(meetings.begin(), meetings.end());

        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<>>
            occupied;
        priority_queue<int, vector<int>, greater<>> available;
        int meeting = 0;
        long long t = 0;
        vector<int> meetingsCount(n, 0);
        int maxFreq = 0;

        for (int i = 0; i < size; i++) {
            t = occupied.size() == n
                    ? max(static_cast<long long>(meetings[i][0]),
                          occupied.top().first)
                    : max(t, static_cast<long long>(meetings[i][0]));

            while (!occupied.empty() && occupied.top().first <= t) {
                available.push(occupied.top().second);
                occupied.pop();
            }

            int meet = -1;
            if (available.empty()) {
                meet = meeting++;
            } else {
                meet = available.top();
                available.pop();
            }
            occupied.emplace(t + meetings[i][1] - meetings[i][0], meet);
            maxFreq = max(maxFreq, ++meetingsCount[meet]);
        }

        for (int i = 0; i < n; i++)
            if (meetingsCount[i] == maxFreq)
                return i;

        return -1;
    }
};