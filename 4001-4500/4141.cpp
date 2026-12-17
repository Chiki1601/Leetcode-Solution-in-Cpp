
class Solution {
public:
    vector<int> memo;
    vector<int>prime;
    int longestGoodSubsequence(vector<int>& nums) {
        int n = nums.size();
        memo.resize(n, -1);
        int mn = *min_element(nums.begin(), nums.end());
        int mx = *max_element(nums.begin(), nums.end());
        int maxDiff = mx - mn;
        prime.resize(maxDiff + 1, true);
        prime[0] = false;
        if(maxDiff >= 1) prime[1] = false;
        for(int i = 2; i <= maxDiff / i; i++){
            if(prime[i]) for(int j = i * i; j <= maxDiff; j += i) prime[j] = false;
        }
        
        int ans = 1;
        for(int i = 0; i < nums.size(); i++){
            ans = max(ans, solve(i, nums));
        }
        return ans;
    }
    int solve(int i, vector<int>& nums){
        if(memo[i] != -1) return memo[i];

        int ans = 1;
        for(int j = 0; j < i; j++){
            int diff = abs(nums[i] - nums[j]);
            if(prime[diff]) ans = max(ans, solve(j, nums) + 1);
        }
        return memo[i] = ans;
    }
};
