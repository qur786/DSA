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
    vector<string> findWords(string& s) {
        int curr = 0;
        for (char c : s) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1) return {};
            curr = nodes[curr].children[index];
        }

        return nodes[curr].words;
    }

public:
    vector<vector<string>> suggestedProducts(vector<string>& products,
                                             string searchWord) {
        sort(products.begin(), products.end());
        vector<vector<string>> answer;
        for (auto& s : products)
            insert(s);
        string search;
        for (char c : searchWord) {
            search.push_back(c);
            answer.push_back(findWords(search));
        }

        return answer;
    }
};