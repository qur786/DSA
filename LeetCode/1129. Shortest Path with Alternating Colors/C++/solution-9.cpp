class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges,
                                         vector<vector<int>>& blueEdges) {
        queue<tuple<int, int, int>>
            nodes; // node, distance, color 0 -> blue, 1 -> red
        vector<vector<int>> redAdj(n), blueAdj(n);
        vector<vector<bool>> visited(n, vector<bool>(2, false));

        for (auto& edge : redEdges)
            redAdj[edge[0]].push_back(edge[1]);
        for (auto& edge : blueEdges)
            blueAdj[edge[0]].push_back(edge[1]);

        nodes.emplace(0, 0, 0);
        nodes.emplace(0, 0, 1);

        visited[0][0] = visited[0][1] = true;

        vector<int> distance(n, INT_MAX);

        while (!nodes.empty()) {
            auto [node, dist, nextColor] = nodes.front();
            nodes.pop();

            distance[node] = min(distance[node], dist);

            auto& adj = nextColor == 0 ? blueAdj : redAdj;
            int newDist = dist + 1;

            for (int n : adj[node])
                if (!visited[n][!nextColor]) {
                    nodes.emplace(n, newDist, !nextColor);
                    visited[n][!nextColor] = true;
                }
        }

        for (int& dist : distance)
            dist = dist == INT_MAX ? -1 : dist;

        return distance;
    }
};