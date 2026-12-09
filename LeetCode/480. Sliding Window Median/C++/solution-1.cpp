class Solution {
private:
    multiset<int> lower;
    multiset<int, greater<>> upper;
    void balance() {
        while (lower.size() > upper.size() + 1) {
            upper.insert(*lower.rbegin());
            lower.erase(prev(lower.end()));
        }
        while (lower.size() < upper.size()) {
            lower.insert(*upper.rbegin());
            upper.erase(prev(upper.end()));
        }
    }
    void erase(int num) {
        auto it1 = lower.find(num);
        if (it1 != lower.end())
            lower.erase(it1);
        else {
            auto it2 = upper.find(num);
            if (it2 != upper.end())
                upper.erase(it2);
        }
        this->balance();
    }
    void insert(int num) {
        if (!upper.empty() && num > *upper.rbegin()) {
            upper.insert(num);
        } else {
            lower.insert(num);
        }
        this->balance();
    }
    double getMedian() {
        if (lower.size() != upper.size())
            return *lower.rbegin();

        return ((double)*lower.rbegin() + (double)*upper.rbegin()) / 2.0;
    }

public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        int left = 0, size = nums.size();
        vector<double> medians;
        medians.reserve(size - k + 1);
        for (int right = 0; right < size; right++) {
            if ((right - left + 1) > k) {
                this->erase(nums[left]);
                left += 1;
            }
            insert(nums[right]);
            if (right >= k - 1) {
                medians.push_back(this->getMedian());
            }
        }

        return medians;
    }
};