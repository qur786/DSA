class Solution {
private:
    bool checkPalindrome(const string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right])
                return false;
            left += 1;
            right -= 1;
        }
        return true;
    }
    void solve(const string& s, vector<string>& sub,
               vector<vector<string>>& answer, int size, int index) {
        if (index >= size) {
            answer.push_back(sub);
            return;
        }

        for (int i = index; i < size; i++) {
            if (!checkPalindrome(s, index, i))
                continue;
            sub.push_back(s.substr(index, i - index + 1));
            solve(s, sub, answer, size, i + 1);
            sub.pop_back();
        }
    }

public:
    vector<vector<string>> partition(string s) {
        vector<vector<string>> answer;
        vector<string> sub;
        int size = s.size();

        solve(s, sub, answer, size, 0);
        return answer;
    }
};