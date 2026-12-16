class Solution {
private:
    multiset<int> lower;
    multiset<int, greater<>> upper;

    void balance() {
        if (lower.size() > upper.size() + 1) {
            upper.insert(*prev(lower.end()));
            lower.erase(prev(lower.end()));
        } else if (upper.size() > lower.size()) {
            lower.insert(*prev(upper.end()));
            upper.erase(prev(upper.end()));
        }
    }
    void erase(int val) {
        if (lower.contains(val)) {
            lower.erase(lower.find(val));
        } else {
            upper.erase(upper.find(val));
        }
        balance();
    }

public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        int left = 0;
        int size = nums.size();
        vector<double> answer;
        answer.reserve(size - k + 1);

        for (int i = 0; i < size; i++) {
            if (!upper.empty() && nums[i] > *upper.rbegin()) {
                upper.insert(nums[i]);
            } else {
                lower.insert(nums[i]);
            }
            balance();

            if (i > k - 1)
                erase(nums[left++]);
            if (i >= k - 1) {
                if (lower.size() != upper.size())
                    answer.push_back((double)*lower.rbegin());
                else
                    answer.push_back(
                        ((double)*lower.rbegin() + (double)*upper.rbegin()) /
                        2.0);
            }
        }

        return answer;
    }
};