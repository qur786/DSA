class Solution {
  private:
    static constexpr int rowD[4] = {1, 0, 0, -1};
    static constexpr int colD[4] = {0, -1, 1, 0};
    string dirs = "DLRU";
    void solve(vector<vector<int>> &maze, int rows, int cols, string &comb,
               vector<string> &answer, int x, int y) {
      if (x == rows - 1 && y == cols - 1) {
        answer.push_back(comb);
        return;
      }

      for (int d = 0; d < 4; d++) {
        int adjX = x + rowD[d];
        int adjY = y + colD[d];

        if (0 <= adjX && adjX < rows && 0 <= adjY && adjY < cols &&
            maze[adjX][adjY]) {
          maze[adjX][adjY] = 0;
          comb.push_back(dirs[d]);
          solve(maze, rows, cols, comb, answer, adjX, adjY);
          comb.pop_back();
          maze[adjX][adjY] = 1;
        }
      }
    }

  public:
    vector<string> ratInMaze(vector<vector<int>> &maze) {
      // code here
      int rows = maze.size(), cols = maze[0].size();
      if (!maze[0][0] || !maze[rows - 1][cols - 1])
        return {};
      vector<string> answer;
      string comb;
      maze[0][0] = 0;
      solve(maze, rows, cols, comb, answer, 0, 0);
      return answer;
    }
};