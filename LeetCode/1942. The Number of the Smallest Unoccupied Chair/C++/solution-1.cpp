class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int size = times.size();
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return times[a][0] < times[b][0]; });
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>
            occupied;
        priority_queue<int, vector<int>, greater<>> chairs;

        for (int i = 0; i < size; i++)
            chairs.push(i);

        for (int i = 0; i < size; i++) {
            int t = times[indices[i]][0];

            while (!occupied.empty() && occupied.top().first <= t) {
                auto [lt, chair] = occupied.top();
                occupied.pop();
                chairs.push(chair);
            }

            if (indices[i] == targetFriend)
                return chairs.top();

            occupied.emplace(times[indices[i]][1], chairs.top());
            chairs.pop();
        }

        return -1;
    }
};