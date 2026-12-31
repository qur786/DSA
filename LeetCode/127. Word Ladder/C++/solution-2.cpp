class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        if (beginWord == endWord)
            return 1;
        unordered_set<string> words(wordList.begin(), wordList.end());
        if (!words.contains(endWord))
            return 0;

        // unordered_map < string, <unordered_set<string>> adj;
        queue<string> nodes;

        int wordCount = wordList.size();

        // for (int i = 0; i < wordCount; i++) {
        //     string word = words[i];
        //     for (int j = 0; j < words[i].size(); j++) {
        //         string temp = word;
        //         for (char c = 'a'; c <= 'z'; c++) {
        //             temp[i] = c;
        //             if (wordList.contains(temp)) {
        //                 adj[word].insert(temp);
        //                 adj[temp].insert(word);
        //             }
        //         }
        //     }
        // }

        nodes.emplace(beginWord);
        words.erase(beginWord);
        int count = 1;
        int ans = INT_MAX;
        while (!nodes.empty()) {
            count += 1;
            int size = nodes.size();
            for (int i = 0; i < size; i++) {
                auto word = nodes.front();
                nodes.pop();

                string temp = word;
                for (int j = 0; j < word.size(); j++) {
                    for (char c = 'a'; c <= 'z'; c++) {
                        temp[j] = c;
                        if (words.erase(temp))
                            if (temp == endWord)
                                return count;
                            else
                                nodes.push(temp);
                    }
                    temp[j] = word[j];
                }
            }
        }

        return 0;
    }
};