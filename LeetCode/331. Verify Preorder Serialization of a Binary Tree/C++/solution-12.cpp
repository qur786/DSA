class Solution {
private:
    void solve(vector<int>& nums, vector<bool>& visited, int size, int& index) {
        if (index >= size)
            return;
        visited[index] = true;
        if (nums[index] == -1)
            return;

        index++;
        solve(nums, visited, size, index);
        index++;
        solve(nums, visited, size, index);
    }

public:
    bool isValidSerialization(string preorder) {
        vector<int> nums;
        stringstream ss(preorder);
        string token;

        while (getline(ss, token, ',')) {
            if (token == "#")
                nums.push_back(-1);
            else
                nums.push_back(stoi(token));
        }
        int size = nums.size();
        vector<bool> visited(size, false);
        int index = 0;
        solve(nums, visited, size, index);

        auto isValid =
            none_of(visited.begin(), visited.end(), [](bool a) { return !a; });

        return isValid && index == size - 1;
    }
};