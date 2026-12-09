class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        unordered_map<int, int> barCount;
        int size = barcodes.size();
        vector<int> answer(size);

        for (int b : barcodes)
            ++barCount[b];
        auto maxIt =
            max_element(barCount.begin(), barCount.end(),
                        [](auto a, auto b) { return a.second < b.second; });

        int i = 0;
        while (i < size && maxIt->second > 0) {
            answer[i] = maxIt->first;
            maxIt->second--;
            i += 2;
            if (i >= size)
                i = 1;
        }

        for (auto it = barCount.begin(); it != barCount.end(); it++) {
            if (maxIt == it)
                continue;
            while (i < size && it->second > 0) {
                answer[i] = it->first;
                it->second--;
                i += 2;
                if (i >= size)
                    i = 1;
            }
        }

        return answer;
    }
};