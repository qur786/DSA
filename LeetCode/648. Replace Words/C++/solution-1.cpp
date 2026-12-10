class Node {
public:
    array<int, 26> children;
    bool isEnd = false;
    Node() { children.fill(-1); }
};
void insert(const string& s, vector<Node>& nodes) {
    int curr = 0;
    for (char c : s) {
        if (nodes[curr].children[c - 'a'] == -1) {
            nodes.emplace_back();
            nodes[curr].children[c - 'a'] = nodes.size() - 1;
        }
        curr = nodes[curr].children[c - 'a'];
    }
    nodes[curr].isEnd = true;
}
string walk(const string& word, vector<Node>& nodes) {
    int curr = 0;
    int size = word.size();
    for (int i = 0; i < size; i++) {
        int index = nodes[curr].children[word[i] - 'a'];
        if (index == -1)
            return "";

        if (nodes[index].isEnd)
            return word.substr(0, i + 1);
        curr = index;
    }
    return "";
}
class Solution {
public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        vector<Node> nodes(1);
        string answer;
        for (auto& dict : dictionary)
            insert(dict, nodes);
        stringstream ss(sentence);
        string token;
        while (getline(ss, token, ' ')) {
            string replaced = walk(token, nodes);
            if (!answer.empty())
                answer.push_back(' ');
            if (replaced.empty())
                answer.append(token);
            else
                answer.append(replaced);
        }

        return answer;
    }
};