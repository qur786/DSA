class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int chair = 0;
        priority_queue<int, vector<int>, greater<>> available;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>
            occupied;
        int size = times.size();
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return times[a][0] < times[b][0]; });

        int i = 0;
        int t = 0;
        while (i < size) {
            t = times[indices[i]][0];

            while (!occupied.empty() && occupied.top().first <= t) {
                available.push(occupied.top().second);
                occupied.pop();
            }

            if (targetFriend == indices[i]) {
                if (available.empty())
                    return chair;
                else
                    return available.top();
            }

            if (available.empty()) {
                occupied.emplace(times[indices[i]][1], chair++);
            } else {
                occupied.emplace(times[indices[i]][1], available.top());
                available.pop();
            }
            i += 1;
        }

        return -1;
    }
};