class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> charCount;
        int size = s.size();
        string answer;

        for (char c : s)
            ++charCount[c];

        priority_queue<pair<int, char>> pq;
        for (auto [ch, count] : charCount)
            pq.emplace(count, ch);

        pair<int, char> previous = {0, '\0'};

        while (!pq.empty()) {
            auto [count, ch] = pq.top();
            pq.pop();
            answer.push_back(ch);

            count -= 1;

            if (previous.first > 0)
                pq.push(previous);
            previous = {count, ch};
        }

        return answer.size() == s.size() ? answer : "";
    }
};