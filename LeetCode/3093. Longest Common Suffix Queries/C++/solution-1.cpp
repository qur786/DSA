class Solution {
private:
    struct Node {
        array<int, 26> children;
        int wordIndex = -1;
        Node() { children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int index, vector<string>& wordsContainer) {
        int curr = 0;
        const string& s = wordsContainer[index];

        int widx = nodes[curr].wordIndex;
        if (widx == -1 || wordsContainer[widx].size() > s.size())
            nodes[curr].wordIndex = index;

        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int idx = s[i] - 'a';
            int next = nodes[curr].children[idx];
            if (next == -1) {
                next = nodes.size();
                nodes.emplace_back();
                nodes[curr].children[idx] = next;
            }
            curr = next;
            int wordIndex = nodes[curr].wordIndex;
            if (wordIndex == -1 || wordsContainer[wordIndex].size() > s.size())
                nodes[curr].wordIndex = index;
        }
    }
    int search(const string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            int next = nodes[curr].children[index];
            if (next == -1)
                break;
            curr = next;
        }

        return nodes[curr].wordIndex;
    }

public:
    vector<int> stringIndices(vector<string>& wordsContainer,
                              vector<string>& wordsQuery) {
        for (int i = 0; i < wordsContainer.size(); i++)
            insert(i, wordsContainer);

        vector<int> answer(wordsQuery.size());

        for (int i = 0; i < wordsQuery.size(); i++)
            answer[i] = search(wordsQuery[i]);

        return answer;
    }
};