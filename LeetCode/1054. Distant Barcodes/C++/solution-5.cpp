class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        int size = barcodes.size();
        unordered_map<int, int> barCount;
        vector<int> result;
        result.reserve(size);
        int maxFreq = 0;

        for (int b : barcodes)
            maxFreq = max(maxFreq, ++barCount[b]);

        priority_queue<pair<int, int>> pq;
        pair<int, int> previous(0, 0);

        for (const auto [bar, count] : barCount)
            pq.emplace(count, bar);

        while (!pq.empty()) {
            auto [count, bar] = pq.top();
            pq.pop();
            count -= 1;
            result.push_back(bar);

            if (previous.first > 0)
                pq.push(previous);

            previous = {count, bar};
        }

        return result;
    }
};