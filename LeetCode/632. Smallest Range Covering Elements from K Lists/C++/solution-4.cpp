class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        int rows = nums.size(), cols = nums[0].size();
        int currMax = INT_MIN;
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<>>
            pq;
        vector<int> answer;
        for (int i = 0; i < rows; i++) {
            currMax = max(currMax, nums[i][0]);
            pq.emplace(nums[i][0], i, 1);
        }

        while (!pq.empty()) {
            auto [val, row, col] = pq.top();
            pq.pop();

            if (answer.empty())
                answer = {val, currMax};
            else if (answer[1] - answer[0] > currMax - val)
                answer = {val, currMax};

            if (col < nums[row].size()) {
                currMax = max(currMax, nums[row][col]);
                pq.emplace(nums[row][col], row, col + 1);
            } else break;
        }

        return answer;
    }
};