class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        int currMax = INT_MIN;
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<>>
            pq;
        int rows = nums.size(), cols = nums[0].size();
        std::optional<pair<int, int>> answer;
        for (int i = 0; i < rows; i++) {
            currMax = max(currMax, nums[i][0]);
            pq.emplace(nums[i][0], i, 1);
        }

        while (!pq.empty()) {
            auto [val, row, col] = pq.top();
            pq.pop();

            if (!answer.has_value() ||
                currMax - val < answer->second - answer->first)
                answer = {val, currMax};

            if (col < nums[row].size()) {
                pq.emplace(nums[row][col], row, col + 1);
                currMax = max(currMax, nums[row][col]);
            } else
                break;
        }

        return {answer->first, answer->second};
    }
};