class Solution {
public:
    string longestWord(vector<string>& words) {
        sort(words.begin(), words.end());
        string answer;
        unordered_set<string> valid = {""};

        for (auto& word : words) {
            string prefix = word.substr(0, word.size() - 1);

            if (valid.count(prefix)) {
                valid.insert(word);

                if (answer.size() < word.size())
                    answer = word;
            }
        }

        return answer;
    }
};