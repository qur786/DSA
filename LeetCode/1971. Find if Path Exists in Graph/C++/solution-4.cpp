class Solution {
private:
    int findRoot(int n, vector<int>& parents) {
        if (parents[n] < 0)
            return n;

        return parents[n] = findRoot(parents[n], parents);
    }
    void merge(int left, int right, vector<int>& parents) {
        if (parents[left] < parents[right])
            swap(parents[left], parents[right]);

        parents[left] += parents[right];
        parents[right] = left;
    }

public:
    bool validPath(int n, vector<vector<int>>& edges, int source,
                   int destination) {
        vector<int> parents(n, -1);

        for (auto& edge : edges) {
            int rootU = findRoot(edge[0], parents);
            int rootV = findRoot(edge[1], parents);
            if (rootU == rootV)
                continue;
            merge(rootU, rootV, parents);
        }

        return findRoot(source, parents) == findRoot(destination, parents);
    }
};