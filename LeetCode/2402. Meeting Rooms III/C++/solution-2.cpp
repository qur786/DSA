class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        int size = meetings.size();
        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<>>
            occupied;
        priority_queue<int, vector<int>, greater<>> available;
        vector<int> count(n, 0);
        int maxFreq = 0;
        int room = 0;
        sort(meetings.begin(), meetings.end());

        long long t = 0;

        for (int i = 0; i < size; i++) {
            t = occupied.size() == n
                    ? max(occupied.top().first,
                          static_cast<long long>(meetings[i][0]))
                    : max(static_cast<long long>(meetings[i][0]), t);

            while (!occupied.empty() && occupied.top().first <= t) {
                available.push(occupied.top().second);
                occupied.pop();
            }

            long long end = t + meetings[i][1] - meetings[i][0];

            if (available.empty()) {
                maxFreq = max(maxFreq, ++count[room]);
                occupied.emplace(end, room++);
            } else {
                maxFreq = max(maxFreq, ++count[available.top()]);
                occupied.emplace(end, available.top());
                available.pop();
            }
        }

        for (int i = 0; i < n; i++)
            if (maxFreq == count[i])
                return i;

        return n - 1;
    }
};