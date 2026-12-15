class Solution {
private:
    bool isPalindrome(string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right])
                return false;
            left += 1;
            right -= 1;
        }

        return true;
    }
    void solve(string& s, vector<string>& comb, vector<vector<string>>& answer,
               int size, int index) {
        if (index >= size)
            answer.push_back(comb);

        for (int i = index; i < size; i++) {
            if (isPalindrome(s, index, i)) {
                comb.push_back(s.substr(index, i - index + 1));
                solve(s, comb, answer, size, i + 1);
                comb.pop_back();
            }
        }
    }

public:
    vector<vector<string>> partition(string s) {
        vector<string> comb;
        vector<vector<string>> answer;
        solve(s, comb, answer, s.size(), 0);

        return answer;
    }
};