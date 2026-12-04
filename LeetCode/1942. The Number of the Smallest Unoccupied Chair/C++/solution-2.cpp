class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int size = times.size();
        long long t = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>
            occupied;
        priority_queue<int, vector<int>, greater<>> available;
        int chair = 0;
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](auto a, auto b) { return times[a][0] < times[b][0]; });

        for (int i = 0; i < size; i++) {
            t = times[indices[i]][0];

            while (!occupied.empty() && occupied.top().first <= t) {
                available.push(occupied.top().second);
                occupied.pop();
            }

            if (indices[i] == targetFriend)
                break;

            if (available.empty()) {
                occupied.emplace(times[indices[i]][1], chair++);
            } else {
                occupied.emplace(times[indices[i]][1], available.top());
                available.pop();
            }
        }

        return available.empty() ? chair : available.top();
    }
};