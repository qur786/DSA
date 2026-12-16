class Solution {
public:
    bool isValidSerialization(string preorder) {
        int count = 1;
        stringstream ss(preorder);
        string token;

        while (getline(ss, token, ',')) {
            count -= 1;
            if (count < 0)
                return false;

            if (token != "#")
                count += 2;
        }

        return count == 0;
    }
};