class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        int size = barcodes.size();
        vector<int> answer(size);
        unordered_map<int, int> barCount;

        for (int n : barcodes)
            barCount[n]++;

        unordered_map<int, int>::iterator mostFrequent = max_element(
            barCount.begin(), barCount.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });

        int index = 0;

        for (auto& [bar, count] : barCount) {
            if (bar == mostFrequent->first) {
                while (count-- > 0) {
                    answer[index] = bar;
                    index += 2;

                    if (index >= size)
                        index = 1;
                }
            }
        }

        for (auto& [bar, count] : barCount) {
            if (bar != mostFrequent->first) {
                while (count-- > 0) {
                    answer[index] = bar;
                    index += 2;

                    if (index >= size)
                        index = 1;
                }
            }
        }

        return answer;
    }
};