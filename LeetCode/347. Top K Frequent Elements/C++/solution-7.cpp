class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        vector<int> answer;
        answer.reserve(k);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

        unordered_map<int, int> numCount;

        for (int n : nums)
            numCount[n]++;

        for (const auto [num, count] : numCount) {
            pq.emplace(count, num);
            if (pq.size() > k)
                pq.pop();
        }

        while (!pq.empty()) {
            answer.push_back(pq.top().second);
            pq.pop();
        }

        return answer;
    }
};