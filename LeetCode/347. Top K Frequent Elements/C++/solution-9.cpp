class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> numCount;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        for (int n : nums)
            numCount[n]++;

        for (auto [n, count] : numCount) {
            pq.emplace(count, n);
            if (pq.size() > k)
                pq.pop();
        }
        vector<int> answer;
        answer.reserve(k);

        while (!pq.empty()) {
            answer.push_back(pq.top().second);
            pq.pop();
        }

        return answer;
    }
};