class Solution {
private:
    void balance(multiset<int>& lower, multiset<int, greater<>>& upper) {
        if (lower.size() > upper.size() + 1) {
            upper.insert(*lower.rbegin());
            lower.erase(prev(lower.end()));
        } else if (lower.size() < upper.size()) {
            lower.insert(*upper.rbegin());
            upper.erase(prev(upper.end()));
        }
    }

public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        multiset<int> lower;
        multiset<int, greater<>> upper;
        int left = 0, size = nums.size();
        vector<double> answer;
        answer.reserve(size - k + 1);

        for (int right = 0; right < size; right++) {
            if (!upper.empty() && nums[right] > *upper.rbegin()) {
                upper.insert(nums[right]);
                balance(lower, upper);
            } else {
                lower.insert(nums[right]);
                balance(lower, upper);
            }

            if (right > k - 1) {
                if (upper.contains(nums[left]))
                    upper.erase(upper.find(nums[left]));
                else
                    lower.erase(lower.find(nums[left]));
                left += 1;
                balance(lower, upper);
            }

            if (right >= k - 1) {
                if (lower.size() != upper.size())
                    answer.push_back(*lower.rbegin());
                else
                    answer.push_back(
                        ((double)*lower.rbegin() + (double)*upper.rbegin()) /
                        2);
            }
        }

        return answer;
    }
};