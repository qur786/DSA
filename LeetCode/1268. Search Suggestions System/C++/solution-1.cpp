struct Node {
    array<int, 26> children;
    bool isEnd = false;
    Node() { this->children.fill(-1); }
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
        }
        this->nodes[curr].isEnd = true;
    }
    void storeEndIndex(string& prefix,
                       unordered_map<string, int>& prefixEndIndex) {
        int curr = 0;
        string comb;
        for (char c : prefix) {
            if (this->nodes[curr].children[c - 'a'] == -1)
                break;
            comb.push_back(c);
            curr = this->nodes[curr].children[c - 'a'];
            prefixEndIndex[comb] = curr;
        }
    }
    void findWords(int rootIndex, string& word, vector<string>& comb) {
        if (comb.size() >= 3)
            return;
        if (this->nodes[rootIndex].isEnd)
            comb.push_back(word);
        if (comb.size() >= 3)
            return;

        for (int i = 0; i < 26; i++) {
            if (this->nodes[rootIndex].children[i] == -1)
                continue;
            word.push_back(i + 'a');
            int tempIndex = rootIndex;
            rootIndex = this->nodes[rootIndex].children[i];
            this->findWords(rootIndex, word, comb);
            rootIndex = tempIndex;
            word.pop_back();
        }
    }
};
class Solution {
private:
    Trie* t = nullptr;

public:
    Solution() { this->t = new Trie(); }
    void insertProducts(const vector<string>& products) {
        for (const auto& product : products) {
            this->t->insert(product);
        }
    }
    vector<vector<string>> suggestedProducts(vector<string>& products,
                                             string searchWord) {
        this->insertProducts(products);
        vector<vector<string>> answer;
        unordered_map<string, int> prefixEndIndex;
        int size = searchWord.size();
        this->t->storeEndIndex(searchWord, prefixEndIndex);
        for (int i = 0; i < size; i++) {
            string word = searchWord.substr(0, i + 1);
            vector<string> comb;
            if (prefixEndIndex.count(word))
                this->t->findWords(prefixEndIndex[word], word, comb);
            answer.push_back(comb);
        }

        return answer;
    }
    ~Solution() { delete this->t; }
};