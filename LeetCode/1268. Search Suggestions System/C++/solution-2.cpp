struct Node {
    array<int, 26> children;
    bool isEnd = false;
    vector<string> suggestions;
    Node() { this->children.fill(-1); }
    void addSuggestion(const string& s) { this->suggestions.push_back(s); }
};

class Trie {
private:
    vector<Node> nodes{1};

public:
    Trie() {}
    void insert(const string& s) {
        int curr = 0;
        for (char c : s) {
            if (this->nodes[curr].children[c - 'a'] == -1) {
                this->nodes[curr].children[c - 'a'] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[c - 'a'];
            this->nodes[curr].addSuggestion(s);
        }
        this->nodes[curr].isEnd = true;
    }

    int search(char c, int curr) { return this->nodes[curr].children[c - 'a']; }

    vector<string> findWords(int curr) {
        auto& suggestions = this->nodes[curr].suggestions;
        int limit = min(3, static_cast<int>(suggestions.size()));

        return vector<string>(suggestions.begin(), suggestions.begin() + limit);
    }
};

class Solution {
private:
    Trie trie;

public:
    void insertProducts(const vector<string>& products) {
        for (const auto& product : products) {
            trie.insert(product);
        }
    }
    vector<vector<string>> suggestedProducts(vector<string>& products,
                                             string searchWord) {
        sort(products.begin(), products.end());
        this->insertProducts(products);
        vector<vector<string>> answer;
        int size = searchWord.size();
        int curr = 0;
        for (int i = 0; i < size; i++) {
            if (curr != -1)
                curr = trie.search(searchWord[i], curr);
            if (curr != -1)
                answer.push_back(move(trie.findWords(curr)));
            else
                answer.emplace_back();
        }

        return answer;
    }
};