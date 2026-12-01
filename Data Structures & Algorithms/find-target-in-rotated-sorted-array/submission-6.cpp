class Solution {
public:
    int search(vector<int>& nums, int target) {
        // find center
        int* l = &nums[0];
        int* r = &nums[nums.size() - 1];
        while (l < r) {
            int* center = (r - l) / 2 + l;
            if (*center >= nums[0]) {
                l = center+1;
            }
            if (*center < nums[nums.size() - 1]) {
                r = center;
            }
        }

        if (target <= nums[nums.size() - 1])
            r = &nums[nums.size() - 1];
        if (target >= nums[0])
            l = &nums[0];

        while (l < r) {
            int* center = (r - l) / 2 + l;
            if (target > *center)
                l = center + 1;
            else if (target < *center)
                r = center;
            else
                return center - &nums[0];
        }

        return *l == target ? l-&nums[0] : -1;
    }
};