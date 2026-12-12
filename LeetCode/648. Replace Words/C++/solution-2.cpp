class Trie {
public:
    vector<Trie*> children{26, nullptr};
    bool isEnd = false;
    void insert(string& word) {
        auto curr = this;
        for (char c : word) {
            if (!curr->children[c - 'a']) {
                curr->children[c - 'a'] = new Trie;
            }
            curr = curr->children[c - 'a'];
        }
        curr->isEnd = true;
    }
    string search(string& word) {
        string comb;
        auto curr = this;
        for (char c : word) {
            if (!curr->children[c - 'a']) {
                return "";
            }
            comb.push_back(c);
            curr = curr->children[c - 'a'];
            if (curr->isEnd)
                return comb;
        }

        return "";
    }
    ~Trie() {
        for (auto child : children)
            delete child;
    }
};
class Solution {
public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        Trie* t = new Trie();

        for (auto dict : dictionary)
            t->insert(dict);
        string answer;
        stringstream ss(sentence);
        string token;

        while (getline(ss, token, ' ')) {
            if (!answer.empty())
                answer.push_back(' ');
            string word = t->search(token);
            if (!word.empty())
                answer.append(word);
            else
                answer.append(token);
        }
        delete t;
        return answer;
    }
};