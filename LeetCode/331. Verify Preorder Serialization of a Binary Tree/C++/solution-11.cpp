class Solution {
public:
    bool isValidSerialization(string preorder) {
        if (preorder == "#")
            return true;
        int slot = 1;

        stringstream ss(preorder);
        string token;

        while (getline(ss, token, ',')) {
            slot -= 1;
            if (slot < 0)
                return false;

            if (token != "#")
                slot += 2;
        }

        return slot == 0;
    }
};