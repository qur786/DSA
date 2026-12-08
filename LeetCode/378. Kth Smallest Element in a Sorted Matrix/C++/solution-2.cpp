class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int rows = matrix.size(), cols = matrix[0].size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<>>
            pq;
        int rowLimit = min(rows, k);

        for (int i = 0; i < rowLimit; i++)
            pq.emplace(matrix[i][0], i, 1);

        while (!pq.empty() && k > 1) {
            auto [val, row, col] = pq.top();
            pq.pop();
            k -= 1;

            if (col < cols) {
                pq.emplace(matrix[row][col], row, col + 1);
            }
        }

        return get<0>(pq.top());
    }
};