class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        auto comparator = [](auto& a, auto& b) {
            return (a[0] * a[0] + a[1] * a[1]) < (b[0] * b[0] + b[1] * b[1]);
        };
        priority_queue<vector<int>, vector<vector<int>>, decltype(comparator)>
            pq(comparator);

        for (auto& point : points) {
            pq.push(point);
            if (pq.size() > k)
                pq.pop();
        }

        vector<vector<int>> answer;

        while (!pq.empty()) {
            answer.push_back(pq.top());
            pq.pop();
        }

        return answer;
    }
};