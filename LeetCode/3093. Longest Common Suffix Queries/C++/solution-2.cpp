class Solution {
private:
    struct Node {
        array<int, 26> next;
        int wordIndex = -1;
        Node() { next.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& word, int idx, vector<string>& words) {
        int curr = 0;
        int size = word.size();
        int widx = nodes[curr].wordIndex;
        if (widx == -1 || words[widx].size() > word.size())
            nodes[curr].wordIndex = idx;
        for (int i = size - 1; i >= 0; i--) {
            int index = word[i] - 'a';
            if (nodes[curr].next[index] == -1) {
                nodes[curr].next[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[index];
            int wordIndex = nodes[curr].wordIndex;
            if (wordIndex == -1 || words[wordIndex].size() > word.size())
                nodes[curr].wordIndex = idx;
        }
    }
    int search(string& word) {
        int curr = 0;
        int size = word.size();
        int ans = nodes[curr].wordIndex;
        for (int i = size - 1; i >= 0; i--) {
            int index = word[i] - 'a';
            if (nodes[curr].next[index] == -1)
                break;
            curr = nodes[curr].next[index];
            ans = nodes[curr].wordIndex;
        }
        return ans;
    }

public:
    vector<int> stringIndices(vector<string>& wordsContainer,
                              vector<string>& wordsQuery) {
        int wordCount = wordsContainer.size();
        for (int i = 0; i < wordCount; i++)
            insert(wordsContainer[i], i, wordsContainer);
        int queryCount = wordsQuery.size();
        vector<int> answer(queryCount);
        for (int i = 0; i < queryCount; i++) {
            answer[i] = search(wordsQuery[i]);
        }
        return answer;
    }
};