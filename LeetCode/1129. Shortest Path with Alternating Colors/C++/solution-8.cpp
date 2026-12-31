class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges,
                                         vector<vector<int>>& blueEdges) {
        vector<int> answer(n, INT_MAX);
        vector<vector<int>> blueAdj(n), redAdj(n);

        for (auto& edge : redEdges)
            redAdj[edge[0]].push_back(edge[1]);
        for (auto& edge : blueEdges)
            blueAdj[edge[0]].push_back(edge[1]);
        queue<tuple<int, int, int>>
            nodes; // node, distance, color. 0 -> blue, 1 -> red;
        vector<vector<bool>> visited(n, vector<bool>(2, false));

        nodes.emplace(0, 0, 0);
        nodes.emplace(0, 0, 1);
        visited[0][0] = true;
        visited[0][1] = true;

        while (!nodes.empty()) {
            auto [node, distance, nextColor] = nodes.front();
            nodes.pop();
            answer[node] = min(answer[node], distance);
            int newDistance = distance + 1;
            auto& adj = nextColor == 0 ? blueAdj : redAdj;

            for (int child : adj[node]) {
                if (!visited[child][nextColor]) {
                    nodes.emplace(child, newDistance, !nextColor);
                    visited[child][nextColor] = true;
                }
            }
        }

        for (int& ans : answer)
            ans = ans == INT_MAX ? -1 : ans;

        return answer;
    }
};