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
                string node = nodes.front();
                nodes.pop();
                for (int d = 0; d < 4; d++) {
                    string next = node;
                    int digit = node[d] - '0';
                    for (int val : {1, -1}) {
                        next[d] = (digit + val + 10) % 10 + '0';
                        if (visited.insert(next).second) {
                            if (target == next)
                                return steps;
                            nodes.push(next);
                        }
                    }
                }
            }
        }

        return -1;
    }
};