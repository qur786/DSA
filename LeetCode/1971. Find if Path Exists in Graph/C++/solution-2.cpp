class Solution {
private:
    int findRoot(int u, vector<int>& parents) {
        if (parents[u] < 0)
            return u;
        return parents[u] = findRoot(parents[u], parents);
    }

public:
    bool validPath(int n, vector<vector<int>>& edges, int source,
                   int destination) {
        if (source == destination)
            return true;
        vector<int> parents(n, -1);

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int rootU = findRoot(u, parents);
            int rootV = findRoot(v, parents);

            if (rootU == rootV)
                continue;

            if (rootU < rootV)
                swap(rootU, rootV);

            parents[rootU] += parents[rootV];
            parents[rootV] = rootU;
        }

        return findRoot(source, parents) == findRoot(destination, parents);
    }
};