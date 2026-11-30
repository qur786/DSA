class Solution {
private:
    string multiply(string s, int count) {
        string result;

        for (int i = 0; i < count; i++)
            result.append(s);

        return result;
    }
    void eval(stack<int>& nums, vector<string>& strs) {
        string s;
        while (strs.back() != "[") {
            s = strs.back() + s;
            strs.pop_back();
        }
        strs.pop_back();
        int count = nums.top();
        nums.pop();
        strs.push_back(multiply(s, count));
    }

public:
    string decodeString(string s) {
        vector<string> strs;
        stack<int> nums;

        string str;
        int num = 0;

        int size = s.size();

        for (int i = 0; i < size; i++) {
            if (isalpha(s[i])) {
                while (i < size && isalpha(s[i])) {
                    str.push_back(s[i]);
                    i += 1;
                }
                strs.push_back(move(str));
                i -= 1;
            } else if (isdigit(s[i])) {
                while (i < size && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i += 1;
                }
                nums.push(num);
                num = 0;
                i -= 1;
            } else if (s[i] == '[') {
                strs.push_back("[");
            } else {
                eval(nums, strs);
            }
        }

        string result;

        for (string str : strs)
            result.append(move(str));

        return result;
    }
};