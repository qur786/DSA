class Solution {
private:
    struct Node {
        array<int, 26> next;
        int word = -1;
        Node() { next.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& s, int idx, vector<string>& words) {
        int size = s.size();
        int curr = 0;
        if (nodes[curr].word == -1 || words[nodes[curr].word].size() > s.size())
            nodes[curr].word = idx;
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            if (nodes[curr].next[index] == -1) {
                nodes[curr].next[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[index];
            if (nodes[curr].word == -1 ||
                words[nodes[curr].word].size() > s.size())
                nodes[curr].word = idx;
        }
    }
    int search(string& s) {
        int size = s.size();
        int curr = 0;
        int ans = nodes[curr].word;
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            curr = nodes[curr].next[index];
            if (curr != -1)
                ans = nodes[curr].word;
            else
                break;
        }

        return ans;
    }

public:
    vector<int> stringIndices(vector<string>& wordsContainer,
                              vector<string>& wordsQuery) {
        for (int i = 0; i < wordsContainer.size(); i++)
            insert(wordsContainer[i], i, wordsContainer);
        vector<int> answer(wordsQuery.size());

        for (int i = 0; i < wordsQuery.size(); i++)
            answer[i] = search(wordsQuery[i]);

        return answer;
    }
};