class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        const int n = nums.size();
        const int min_num = *min_element(nums.begin(), nums.end());

        if(min_num < 0) {
            for(auto &u:nums) {
                u -= min_num;
            }
        }

        const int mx = accumulate(nums.begin(), nums.end(), 0);

        vector<vector<vector<bool>>>dp1(n, vector<vector<bool>>(n+1, vector<bool>(mx+1)));
        dp1[0][0][0] = true;
        dp1[0][1][nums[0]] = true;

        for(int i=1;i<n;i++) {
            for(int j=0;j<=n;j++) {
                for(int k=0;k<=mx;k++) {
                    dp1[i][j][k] = dp1[i-1][j][k];

                    if(nums[i] <= k and j > 0 and dp1[i-1][j-1][k-nums[i]]) {
                        dp1[i][j][k] = true;
                    }
                }
            }
        }

        vector<vector<vector<bool>>>dp2(n, vector<vector<bool>>(n+1, vector<bool>(mx+1)));
        dp2[n-1][0][0] = true;
        dp2[n-1][1][nums[n-1]] = true;

        for(int i=n-2;i>=0;i--) {
            for(int j=0;j<=n;j++) {
                for(int k=0;k<=mx;k++) {
                    dp2[i][j][k] = dp2[i+1][j][k];

                    if(nums[i] <= k and j > 0 and dp2[i+1][j-1][k-nums[i]]) {
                        dp2[i][j][k] = true;
                    }
                }
            }
        }

        int ans = 1;
        for(int i=0;i<n;i++) {
            if(i > 0 and i < n-1) {
                for(int j=0;j<=n;j++) {
                    for(int k=0;k<=mx;k++) {
                        if(dp1[i-1][j][k] and dp2[i+1][j][k]) {
                            ans = max(ans, 2*j+1);
                        }
                    }
                }
            }

            if(i < n-1) {
                for(int j=0;j<=n;j++) {
                    for(int k=0;k<=mx;k++) {
                        if(dp1[i][j][k] and dp2[i+1][j][k]) {
                            ans = max(ans, 2*j);
                        }
                    }
                }
            }
        }

        return ans;
    }
};
