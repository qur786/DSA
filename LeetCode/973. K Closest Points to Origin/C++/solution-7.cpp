class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        vector<vector<int>> answer;
        auto comparator = [](auto & a, auto & b) {
            return (a[0] * a[0] + a[1] * a[1]) < (b[0] * b[0] + b[1] * b[1]);
        };
        priority_queue<vector<int>, vector<vector<int>>, decltype(comparator)> pq;

        for (auto & v : points) {
            pq.push(v);
            if (pq.size() > k) pq.pop();
        }

        while (!pq.empty()) {
            answer.push_back(pq.top()); pq.pop();
        }

        return answer;
    }
};