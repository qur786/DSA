class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int n = times.size();
        int chair = 0;
        vector<int> indices(n);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return times[a][0] < times[b][0]; });
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>
            occupied;
        priority_queue<int, vector<int>, greater<>> available;
        for (int i = 0; i < n; i++) {
            int t = times[indices[i]][0];
            while (!occupied.empty() && t >= occupied.top().first) {
                available.push(occupied.top().second);
                occupied.pop();
            }
            if (indices[i] == targetFriend)
                if (available.empty())
                    return chair;
                else
                    return available.top();

            if (available.empty())
                occupied.emplace(times[indices[i]][1], chair++);
            else {
                occupied.emplace(times[indices[i]][1], available.top());
                available.pop();
            }
        }

        return -1;
    }
};