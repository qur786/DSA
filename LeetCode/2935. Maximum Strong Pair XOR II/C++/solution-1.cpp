class Solution {
private:
    struct Node {
        array<int, 2> children;
        int count = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num, int high) {
        int curr = 0;
        while (high >= 0) {
            int bit = (num >> high) & 1;
            if (this->nodes[curr].children[bit] == -1) {
                this->nodes[curr].children[bit] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[bit];
            this->nodes[curr].count += 1;
            high -= 1;
        }
    }
    int getMaxXor(int num, int high) {
        int curr = 0;
        int ans = 0;
        while (high >= 0) {
            int bit = (num >> high) & 1;
            ans <<= 1;
            if (this->nodes[curr].children[!bit] != -1 &&
                this->nodes[this->nodes[curr].children[!bit]].count > 0) {
                ans |= 1;
                curr = this->nodes[curr].children[!bit];
            } else
                curr = this->nodes[curr].children[bit];
            if (this->nodes[curr].count == 0)
                return 0;
            high -= 1;
        }

        return ans;
    }
    void erase(int num, int high) {
        int curr = 0;
        while (high >= 0) {
            int bit = (num >> high) & 1;
            curr = this->nodes[curr].children[bit];
            this->nodes[curr].count -= 1;
            high -= 1;
        }
    }

public:
    int maximumStrongPairXor(vector<int>& nums) {
        int size = nums.size();
        sort(nums.begin(), nums.end());
        int maxElement = nums.back();
        int high = 0;
        int answer = 0;

        while ((maxElement >> high) > 1)
            high += 1;
        int left = 0;
        for (int right = 0; right < size; right++) {
            this->insert(nums[right], high);
            while (left < right && nums[right] > 2 * nums[left]) {
                this->erase(nums[left], high);
                left += 1;
            }

            answer = max(answer, this->getMaxXor(nums[right], high));
        }

        return answer;
    }
};