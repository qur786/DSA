class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        int size = meetings.size();
        vector<int> count(n, 0);
        int maxMeetings = 0;
        long long t = 0;
        sort(meetings.begin(), meetings.end());

        priority_queue<int, vector<int>, greater<>> available;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<>>
            occupied;

        for (int i = 0; i < n; i++)
            available.push(i);

        for (int i = 0; i < size; i++) {
            t = occupied.size() == n ? max(occupied.top().first, (long long)meetings[i][0])
                                     : max((long long)meetings[i][0], t);
            while (!occupied.empty() && occupied.top().first <= t) {
                available.push(occupied.top().second);
                occupied.pop();
            }

            maxMeetings = max(maxMeetings, ++count[available.top()]);
            occupied.emplace(t + meetings[i][1] - meetings[i][0],
                             available.top());
            available.pop();
        }

        for (int i = 0; i < n; i++)
            if (count[i] == maxMeetings)
                return i;

        return -1;
    }
};