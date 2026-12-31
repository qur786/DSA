class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int size = edges.size() + 1;
        vector<int> edgeCount(size, 0);

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            u--;
            v--;
            edgeCount[u]++;
            edgeCount[v]++;
        }

        for (int i = 0; i < size; i++)
            if (edgeCount[i] == size - 1)
                return i + 1;

        return 0;
    }
};