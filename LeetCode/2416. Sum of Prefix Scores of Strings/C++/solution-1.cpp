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
            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }

            curr = this->nodes[curr].children[index];
            this->nodes[curr].count += 1;
        }
    }

    int getOccurences(string& s) {
        int curr = 0;
        int occur = 0;
        for (char c : s) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1)
                break;

            curr = this->nodes[curr].children[index];
            occur += this->nodes[curr].count;
        }

        return occur;
    }

public:
    vector<int> sumPrefixScores(vector<string>& words) {
        for (auto& word : words)
            this->insert(word);
        vector<int> answer;
        answer.reserve(words.size());
        for (auto& word : words)
            answer.push_back(this->getOccurences(word));

        return answer;
    }
};