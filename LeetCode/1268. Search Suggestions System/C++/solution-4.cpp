class Solution {
private:
    struct Node {
        array<int, 26> children;
        vector<string> words;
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
            if (nodes[curr].words.size() < 3)
                nodes[curr].words.push_back(s);
        }
    }
    vector<string> searchWords(string& s) {
        int curr = 0;
        for (char c : s) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1)
                return {};
            curr = nodes[curr].children[index];
        }

        return nodes[curr].words;
    }

public:
    vector<vector<string>> suggestedProducts(vector<string>& products,
                                             string searchWord) {
        sort(products.begin(), products.end());
        for (auto& word : products)
            insert(word);
        vector<vector<string>> answer;
        string prefix;
        for (char c : searchWord) {
            prefix.push_back(c);
            answer.push_back(searchWords(prefix));
        }

        return answer;
    }
};