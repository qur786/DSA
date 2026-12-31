class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        if (target == "0000")
            return 0;
        unordered_set<string> visited;
        for (string& deadend : deadends)
            visited.insert(deadend);
        if (visited.contains("0000"))
            return -1;
        queue<string> nodes;
        nodes.push("0000");
        visited.insert("0000");
        int steps = 0;

        while (!nodes.empty()) {
            steps += 1;
            int size = nodes.size();
            for (int i = 0; i < size; i++) {
                auto node = nodes.front();
                nodes.pop();
                for (int d = 0; d < 4; d++) {
                    char ch = node[d];
                    int digit = ch - '0';
                    string afterNode = node;
                    afterNode[d] = (digit + 1 + 10) % 10 + '0';
                    string beforeNode = node;
                    beforeNode[d] = (digit - 1 + 10) % 10 + '0';
                    if (!visited.contains(afterNode)) {
                        visited.insert(afterNode);
                        nodes.push(afterNode);
                        if (target == afterNode)
                            return steps;
                    }
                    if (!visited.contains(beforeNode)) {
                        visited.insert(beforeNode);
                        nodes.push(beforeNode);
                        if (target == beforeNode)
                            return steps;
                    }
                }
            }
        }

        return -1;
    }
};