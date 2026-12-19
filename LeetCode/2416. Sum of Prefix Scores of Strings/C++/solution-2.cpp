class Solution {
private:
    struct Node {
        array<int, 26> children;
        int count = 0;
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
            nodes[curr].count += 1;
        }
    }
    int getSum(string& s) {
        int curr = 0;
        int sum = 0;
        for (char c : s) {
            int index = c - 'a';
            curr = nodes[curr].children[index];
            sum += nodes[curr].count;
        }

        return sum;
    }

public:
    vector<int> sumPrefixScores(vector<string>& words) {
        int size = words.size();
        vector<int> answer(size);
        for (auto& word : words)
            insert(word);
        for (int i = 0; i < size; i++)
            answer[i] = getSum(words[i]);

        return answer;
    }
};