class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        if (beginWord == endWord)
            return 1;
        unordered_set<string> words(wordList.begin(), wordList.end());
        if (!words.contains(endWord))
            return 0;
        queue<string> nodes;
        int cost = 1;
        words.erase(beginWord);
        nodes.push(beginWord);

        while (!nodes.empty()) {
            int size = nodes.size();
            cost += 1;
            for (int i = 0; i < size; i++) {
                string word = nodes.front();
                nodes.pop();
                string temp = word;
                for (int j = 0; j < word.size(); j++) {
                    for (char c = 'a'; c <= 'z'; c++) {
                        temp[j] = c;
                        if (temp == endWord)
                            return cost;
                        if (words.erase(temp))
                            nodes.push(temp);
                    }
                    temp[j] = word[j];
                }
            }
        }

        return 0;
    }
};