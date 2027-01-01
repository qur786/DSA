class Solution {
private:
    struct Node {
        array<int, 2> next;
        int count = 0;
        Node() { next.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            if (nodes[curr].next[bit] == -1) {
                nodes[curr].next[bit] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[bit];
            nodes[curr].count += 1;
            HIGH -= 1;
        }
    }
    void erase(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            curr = nodes[curr].next[bit];
            nodes[curr].count -= 1;
            HIGH -= 1;
        }
    }
    int getMaxXor(int num, int HIGH) {
        int curr = 0;
        int ans = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            ans <<= 1;
            int opposite = nodes[curr].next[!bit];
            int same = nodes[curr].next[bit];
            if (opposite != -1 && nodes[opposite].count > 0) {
                ans |= 1;
                curr = opposite;
            } else
                curr = same;
            HIGH -= 1;
        }

        return ans;
    }

public:
    vector<int> maxGeneticDifference(vector<int>& parents,
                                     vector<vector<int>>& queries) {
        int size = parents.size();
        int queryCount = queries.size();
        vector<vector<int>> adj(size);
        int root;
        int HIGH = 0;
        int maxElement = parents.size();
        maxElement = max(
            maxElement,
            (*max_element(queries.begin(), queries.end(),
                          [](auto& a, auto& b) { return a[1] < b[1]; }))[1]);
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        vector<vector<pair<int, int>>> nodeQueries(size);
        vector<int> answer(queryCount);
        for (int i = 0; i < size; i++) {
            if (parents[i] == -1)
                root = i;
            else
                adj[parents[i]].push_back(i);
        }
        for (int i = 0; i < queryCount; i++)
            nodeQueries[queries[i][0]].emplace_back(queries[i][1], i);

        stack<pair<int, bool>> st;
        st.emplace(root, false);
        while (!st.empty()) {
            auto& [node, processed] = st.top();
            if (!processed) {
                insert(node, HIGH);
                for (auto [val, idx] : nodeQueries[node])
                    answer[idx] = getMaxXor(val, HIGH);
                for (int n : adj[node])
                    st.emplace(n, false);
                processed = true;
            } else {
                erase(node, HIGH);
                st.pop();
            }
        }

        return answer;
    }
};