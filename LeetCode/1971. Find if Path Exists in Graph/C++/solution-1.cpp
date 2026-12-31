class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source,
                   int destination) {
        if (source == destination)
            return true;
        vector<vector<int>> adj(n);
        vector<bool> visited(n, false);
        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        queue<int> nodes;
        nodes.push(source);
        visited[source] = true;

        while (!nodes.empty()) {
            auto node = nodes.front();
            nodes.pop();
            for (int child : adj[node]) {
                if (!visited[child]) {
                    if (child == destination)
                        return true;
                    visited[child] = true;
                    nodes.push(child);
                }
            }
        }

        return false;
    }
};