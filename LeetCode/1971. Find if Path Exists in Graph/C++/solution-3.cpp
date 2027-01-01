class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source,
                   int destination) {
        if (source == destination)
            return true;
        vector<vector<int>> adj(n);
        vector<bool> visited(n, false);
        for (auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        stack<int> st;
        st.push(source);
        visited[source] = true;

        while (!st.empty()) {
            auto node = st.top();
            st.pop();

            for (int n : adj[node]) {
                if (n == destination)
                    return true;
                if (!visited[n]) {
                    st.push(n);
                    visited[n] = true;
                }
            }
        }

        return false;
    }
};