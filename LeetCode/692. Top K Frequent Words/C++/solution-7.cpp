class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        auto comparator = [](auto& a, auto& b) {
            return a.second == b.second ? a.first < b.first
                                        : a.second > b.second;
        };
        priority_queue<pair<string, int>, vector<pair<string, int>>,
                       decltype(comparator)>
            pq(comparator);
        vector<string> answer;
        answer.reserve(k);
        unordered_map<string, int> wordCount;
        for (string& word : words)
            wordCount[word]++;

        for (auto& p : wordCount) {
            pq.push(p);
            if (pq.size() > k)
                pq.pop();
        }

        while (!pq.empty()) {
            answer.push_back(pq.top().first);
            pq.pop();
        }

        reverse(answer.begin(), answer.end());

        return answer;
    }
};