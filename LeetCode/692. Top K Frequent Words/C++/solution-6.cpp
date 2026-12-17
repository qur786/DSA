class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        vector<string> answer;
        answer.reserve(k);
        unordered_map<string, int> wordCount;
        auto comparator = [](auto& a, auto& b) {
            return a.second == b.second ? a.first < b.first
                                        : a.second > b.second;
        };
        priority_queue<pair<string, int>, vector<pair<string, int>>,
                       decltype(comparator)>
            pq;

        for (auto& word : words)
            wordCount[word]++;
        for (auto& p : wordCount) {
            pq.push(p);
            if (pq.size() > k)
                pq.pop();
        }

        while (!pq.empty()) {
            answer.push_back(pq.top().first); pq.pop();
        }

        reverse(answer.begin(), answer.end());

        return answer;
    }
};