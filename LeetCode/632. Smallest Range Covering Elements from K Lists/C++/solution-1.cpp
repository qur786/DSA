class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        int currMax = INT_MIN;
        int rows = nums.size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                       greater<>>
            pq;

        for (int i = 0; i < rows; i++) {
            currMax = max(currMax, nums[i][0]);
            pq.emplace(nums[i][0], i, 1);
        }

        vector<int> smallestRange = {get<0>(pq.top()), currMax};

        while (!pq.empty()) {
            auto [val, row, col] = pq.top();
            pq.pop();

            if (col < nums[row].size()) {
                pq.emplace(nums[row][col], row, col + 1);
                currMax = max(currMax, nums[row][col]);
            } else
                break;

            int range = currMax - get<0>(pq.top());
            int srange = smallestRange[1] - smallestRange[0];

            if (range < srange)
                smallestRange = {get<0>(pq.top()), currMax};
        }

        return smallestRange;
    }
};