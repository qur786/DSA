class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> numCount;
        auto comparator = [](auto& a, auto& b) { return a.second > b.second; };
        priority_queue<pair<int, int>, vector<pair<int, int>>,
                       decltype(comparator)>
            pq;
        for (int n : nums)
            numCount[n]++;
        for (auto& p : numCount)
           { pq.push(p); if (pq.size() > k) pq.pop();}
        vector<int> answer;
        answer.reserve(k);

        while (!pq.empty()) {
            answer.push_back(pq.top().first);
            pq.pop();
        }

        return answer;
    }
};