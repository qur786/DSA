class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        if (beginWord == endWord)
            return 1;
        unordered_set<string> words(wordList.begin(), wordList.end());
        if (!words.contains(endWord))
            return 0;

        unordered_set<string> first, second, next;
        first.insert(beginWord);
        second.insert(endWord);
        words.erase(beginWord);
        words.erase(endWord);

        int count = 1;

        while (!first.empty() && !second.empty()) {
            count += 1;
            if (second.size() < first.size())
                swap(first, second);
            int size = first.size();
            for (int i = 0; i < size; i++) {
                auto word = *(first.begin());
                first.erase(first.begin());

                string temp = word;
                for (int j = 0; j < word.size(); j++) {
                    for (char c = 'a'; c <= 'z'; c++) {
                        temp[j] = c;
                        if (second.contains(temp))
                            return count;
                        if (words.erase(temp))
                            next.insert(temp);
                    }
                    temp[j] = word[j];
                }
            }
            swap(next, first);
        }

        return 0;
    }
};