class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        vector<string> answer;
        answer.reserve(k);

        auto comparator = [](const auto a, const auto b) {
            return a.first == b.first ? a.second < b.second : a.first > b.first;
        };

        priority_queue<pair<int, string>, vector<pair<int, string>>,
                       decltype(comparator)>
            pq(comparator);
        unordered_map<string, int> wordCount;

        for (const string& word : words)
            wordCount[word]++;

        for (const auto& [word, count] : wordCount) {
            pq.emplace(count, word);
            if (pq.size() > k)
                pq.pop();
        }

        while (!pq.empty()) {
            answer.push_back(pq.top().second);
            pq.pop();
        }

        reverse(answer.begin(), answer.end());

        return answer;
    }
};