class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        int size = tasks.size();
        int t = 0;
        unordered_map<char, int> taskCount;
        int maxFreq = 0, maxFreqCount = 0;

        for (char c : tasks)
            maxFreq = max(maxFreq, ++taskCount[c]);

        for (auto [ch, count] : taskCount)
            if (maxFreq == count)
                maxFreqCount++;

        int dur = (maxFreq - 1) * (n + 1) + maxFreqCount;

        return max(dur, static_cast<int>(tasks.size()));
    }
};