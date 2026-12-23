class Solution {
    struct Node {
        array<int, 26> children;
        int score = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& s) {
        int curr = 0;
        for (char c : s) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
            nodes[curr].score += 1;
        }
    }
    int getScore(string& s) {
        int curr = 0;
        int score = 0;
        for (char c : s) {
            int index = c - 'a';
            curr = nodes[curr].children[index];
            score += nodes[curr].score;
        }

        return score;
    }

public:
    vector<int> sumPrefixScores(vector<string>& words) {
        int size = words.size();
        for (string& s : words)
            insert(s);
        vector<int> answer;
        answer.reserve(size);
        for (string& s : words)
            answer.push_back(getScore(s));

        return answer;
    }
};