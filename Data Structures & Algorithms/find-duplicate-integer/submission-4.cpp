class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int* fastPtr = &nums[0];
        int* slowPtr = &nums[0];
        do {
            slowPtr = &nums[*slowPtr];
            fastPtr = &nums[*fastPtr];
            fastPtr = &nums[*fastPtr];
        } while (*fastPtr != *slowPtr);
        int* secondslowPtr = &nums[0];
        while (*secondslowPtr != *slowPtr) {
            secondslowPtr = &nums[*secondslowPtr];
            slowPtr = &nums[*slowPtr];
        }
        return *slowPtr;
    }
};