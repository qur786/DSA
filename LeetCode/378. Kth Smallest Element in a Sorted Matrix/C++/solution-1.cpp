class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<>>
            pq;
        int rows = matrix.size(), cols = matrix[0].size();
        int n = 1;

        for (int i = 0; i < rows; i++)
            pq.emplace(matrix[i][0], i, 1);

        while (n < k) {
            auto [key, row, col] = pq.top();
            pq.pop();

            if (col < cols) {
                pq.emplace(matrix[row][col], row, col + 1);
            }
            n += 1;
        }

        return get<0>(pq.top());
    }
};