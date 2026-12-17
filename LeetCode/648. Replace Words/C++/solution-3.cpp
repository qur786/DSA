class Solution {
private:
    struct Node {
        array<int, 26> children;
        string word;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& word) {
        int curr = 0;
        for (char c : word) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
        }
        this->nodes[curr].word = word;
    }
    string search(string& word) {
        int curr = 0;
        for (char c : word) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1)
                break;
            curr = this->nodes[curr].children[index];
            if (!this->nodes[curr].word.empty())
                return this->nodes[curr].word;
        }
        return word;
    }

public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        for (auto& word : dictionary)
            this->insert(word);
        stringstream ss(sentence);
        string word;
        string answer;
        while (getline(ss, word, ' ')) {
            if (!answer.empty())
                answer.push_back(' ');
            answer.append(search(word));
        }

        return answer;
    }
};