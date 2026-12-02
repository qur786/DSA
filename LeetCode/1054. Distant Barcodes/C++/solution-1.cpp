class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        int size = barcodes.size();
        unordered_map<int, int> barCount;

        for (int n : barcodes)
            barCount[n]++;

        vector<int> answer;
        answer.reserve(size);

        priority_queue<pair<int, int>> pq;
        pair<int, int> previous(0, 0);

        for (const auto& [num, count] : barCount)
            pq.emplace(count, num);

        while (!pq.empty()) {
            auto [count, num] = pq.top();
            pq.pop();
            count--;
            answer.push_back(num);

            if (previous.first > 0)
                pq.emplace(previous);

            previous = {count, num};
        }

        return answer;
    }
};