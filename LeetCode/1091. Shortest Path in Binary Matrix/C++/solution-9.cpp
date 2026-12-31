class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        if (grid[0][0] || grid[rows - 1][cols - 1])
            return -1;
        const int rowD[8] = {0, 0, 1, -1, 1, 1, -1, -1};
        const int colD[8] = {1, -1, 0, 0, 1, -1, 1, -1};
        queue<tuple<int, int, int>> nodes;
        nodes.emplace(0, 0, 1);
        grid[0][0] = 1;

        while (!nodes.empty()) {
            auto [x, y, count] = nodes.front();
            if (x == rows - 1 && y == cols - 1)
                return count;
            nodes.pop();

            for (int d = 0; d < 8; d++) {
                int adjX = x + rowD[d];
                int adjY = y + colD[d];

                if (0 <= adjX && adjX < rows && 0 <= adjY && adjY < cols &&
                    !grid[adjX][adjY]) {
                    nodes.emplace(adjX, adjY, count + 1);
                    grid[adjX][adjY] = 1;
                }
            }
        }

        return -1;
    }
};