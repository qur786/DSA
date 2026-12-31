class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        if (target == "0000")
            return 0;
        bitset<10000> visited;
        for (string& deadend : deadends)
            visited.set(stoi(deadend));
        if (visited.test(0))
            return -1;
        queue<int> nodes;
        nodes.push(0);
        visited.set(0);
        int steps = 0;
        int goal = stoi(target);
        while (!nodes.empty()) {
            steps += 1;
            int size = nodes.size();
            for (int i = 0; i < size; i++) {
                int node = nodes.front();
                nodes.pop();
                for (int place = 1; place <= 1000; place *= 10) {
                    int digit = (node / place) % 10;
                    int up = node + (digit == 9 ? -9 : 1) * place;
                    int down = node + (digit == 0 ? 9 : -1) * place;
                    if (!visited.test(up)) {
                        if (goal == up)
                            return steps;
                        visited.set(up);
                        nodes.push(up);
                    }
                    if (!visited.test(down)) {
                        if (goal == down)
                            return steps;
                        visited.set(down);
                        nodes.push(down);
                    }
                }
            }
        }

        return -1;
    }
};