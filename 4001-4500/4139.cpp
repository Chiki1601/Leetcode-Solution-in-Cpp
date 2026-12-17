class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        int n = nums.size();
        if(n % 2 != 0) return (n/2) + 1;
        else return n/2;
    }
};
