class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        vector<int> answer;
        int rows = nums.size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<>>
            pq;
        int currMax = INT_MIN;

        for (int i = 0; i < rows; i++) {
            currMax = max(currMax, nums[i][0]);
            pq.emplace(nums[i][0], i, 1);
        }

        while (!pq.empty()) {
            auto [val, row, col] = pq.top();
            pq.pop();
            if (answer.empty() || (answer[1] - answer[0]) > (currMax - val))
                answer = {val, currMax};

            if (col < nums[row].size()) {
                currMax = max(currMax, nums[row][col]);
                pq.emplace(nums[row][col], row, col + 1);
            } else
                break;
        }

        return answer;
    }
};