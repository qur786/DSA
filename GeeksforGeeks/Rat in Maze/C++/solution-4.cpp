class Solution {
  private:
    static constexpr int rowD[4] = {1, 0, 0, -1};
    static constexpr int colD[4] = {0, -1, 1, 0};
    static constexpr char dirs[4] = {'D', 'L', 'R', 'U'};
    void solve(vector<vector<int>> &maze, int rows, int cols, int x, int y,
               string &comb, vector<string> &answer) {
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
          solve(maze, rows, cols, adjX, adjY, comb, answer);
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
      maze[0][0] = 0;
      string comb;
      vector<string> answer;
      solve(maze, rows, cols, 0, 0, comb, answer);
      return answer;
    }
};