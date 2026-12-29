class Solution {
public:
    vector<int> maxGeneticDifference(vector<int>& parents,
                                     vector<vector<int>>& queries) {
        int parentSize = parents.size();
        int queryCount = queries.size();
        vector<int> answer(queryCount);

        for (int i = 0; i < queryCount; i++) {
            int node = queries[i][0];
            int val = queries[i][1];
            int maxXor = 0;
            while (node != -1) {
                maxXor = max(maxXor, node ^ val);
                node = parents[node];
            }
            answer[i] = maxXor;
        }

        return answer;
    }
};