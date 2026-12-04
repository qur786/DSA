class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        int size = barcodes.size();
        vector<int> answer;
        answer.reserve(size);
        unordered_map<int, int> charCount;

        for (int n : barcodes)
            ++charCount[n];

        pair<int, int> previous = {0, 0};
        priority_queue<pair<int, int>> pq;

        for (const auto [n, count] : charCount)
            pq.emplace(count, n);

        while (!pq.empty()) {
            auto [count, n] = pq.top();
            pq.pop();
            count--;
            answer.push_back(n);

            if (previous.first > 0)
                pq.push(previous);

            previous = {count, n};
        }

        return answer;
    }
};