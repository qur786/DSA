class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        unordered_map<char, int> taskCount;
        int maxFreq = 0, maxFreqCount = 0;

        for (char c : tasks)
            maxFreq = max(maxFreq, ++taskCount[c]);

        for (const auto [ch, count] : taskCount)
            if (count == maxFreq)
                maxFreqCount++;

        int duration = (maxFreq - 1) * (n + 1) + maxFreqCount;

        return max(duration, static_cast<int>(tasks.size()));
    }
};