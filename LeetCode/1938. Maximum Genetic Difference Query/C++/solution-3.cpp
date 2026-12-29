class Solution {
private:
    struct Node {
        array<int, 2> children;
        int count = 0;
        Node() { children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            if (nodes[curr].children[bit] == -1) {
                nodes[curr].children[bit] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[bit];
            nodes[curr].count += 1;
            HIGH -= 1;
        }
    }
    int getMaxXor(int num, int HIGH) {
        int curr = 0;
        int ans = 0;
        while (HIGH >= 0) {
            ans <<= 1;
            int bit = (num >> HIGH) & 1;
            int opposite = nodes[curr].children[!bit];
            int same = nodes[curr].children[bit];
            if (opposite != -1 && nodes[opposite].count > 0) {
                ans |= 1;
                curr = opposite;
            } else
                curr = same;

            HIGH -= 1;
        }

        return ans;
    }
    void erase(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            curr = nodes[curr].children[bit];
            nodes[curr].count -= 1;
            HIGH -= 1;
        }
    }

public:
    vector<int> maxGeneticDifference(vector<int>& parents,
                                     vector<vector<int>>& queries) {
        int parentSize = parents.size();
        int queryCount = queries.size();
        vector<int> answer(queryCount);
        int maxElement = parents.size();
        auto it = max_element(queries.begin(), queries.end(),
                              [](auto& a, auto& b) { return a[1] < b[1]; });
        maxElement = max(maxElement, (*it)[1]);
        int HIGH = 0;
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;

        vector<vector<int>> adj(parentSize);
        vector<vector<int>> queryMap(parentSize);
        stack<pair<int, bool>> st;
        int root = -1;
        for (int i = 0; i < parentSize; i++)
            if (parents[i] == -1)
                root = i;
            else
                adj[parents[i]].push_back(i);

        for (int i = 0; i < queryCount; i++)
            queryMap[queries[i][0]].push_back(i);

        st.emplace(root, false);

        while (!st.empty()) {
            auto& [node, isProcessed] = st.top();
            if (isProcessed) {
                erase(node, HIGH);
                st.pop();
                continue;
            }
            isProcessed = true;
            insert(node, HIGH);
            for (auto& qIdx : queryMap[node])
                answer[qIdx] = getMaxXor(queries[qIdx][1], HIGH);
            for (int n : adj[node])
                st.emplace(n, false);
        }

        return answer;
    }
};