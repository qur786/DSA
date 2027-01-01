class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        if (target == "0000")
            return 0;
        int cost = 0;
        bitset<10000> visited;
        for (string& word : deadends)
            visited.set(stoi(word));
        int goal = stoi(target);
        if (visited.test(0))
            return -1;

        queue<int> nodes;
        nodes.push(0);
        visited.set(0);

        while (!nodes.empty()) {
            cost += 1;
            int size = nodes.size();
            for (int i = 0; i < size; i++) {

                auto node = nodes.front();
                nodes.pop();

                for (int place = 1; place <= 1000; place *= 10) {
                    int digit = (node / place) % 10;
                    int up = node + (digit == 9 ? -9 : 1) * place;
                    int down = node + (digit == 0 ? 9 : -1) * place;

                    if (up == goal || down == goal)
                        return cost;
                    if (!visited.test(up)) {
                        visited.set(up);
                        nodes.push(up);
                    }
                    if (!visited.test(down)) {
                        visited.set(down);
                        nodes.push(down);
                    }
                }
            }
        }

        return -1;
    }
};