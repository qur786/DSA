class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        unordered_map<int, int> barCount;
        priority_queue<pair<int, int>> pq;
        int size = barcodes.size();
        vector<int> answer;
        answer.reserve(size);

        for (int b : barcodes)
            barCount[b]++;
        for (auto [b, count] : barCount)
            pq.emplace(count, b);
        pair<int, int> previous = {0, -1};
        while (!pq.empty()) {
            auto [count, b] = pq.top();
            pq.pop();
            answer.push_back(b);
            count -= 1;
            if (previous.first > 0)
                pq.push(previous);
            previous = {count, b};
        }

        return answer;
    }
};