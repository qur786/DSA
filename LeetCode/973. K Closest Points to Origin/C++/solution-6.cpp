class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        int size = points.size();
        vector<vector<int>> answer;
        priority_queue<pair<long long, int>>
            pq;

        for (int i = 0; i < size; i++) {
            int x = points[i][0];
            int y = points[i][1];
            pq.emplace(x * x + y * y, i);

            if (pq.size() > k)
                pq.pop();
        }

        while (!pq.empty()) {
            answer.push_back(points[pq.top().second]);

            pq.pop();
        }

        return answer;
    }
};