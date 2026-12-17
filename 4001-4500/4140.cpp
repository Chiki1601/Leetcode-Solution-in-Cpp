class Solution {
public:
    vector<int> sum(vector<int>& nums, vector<int>& arr){

        int n = nums.size();

        for(int i = 0; i < n; i++){

            auto num = nums[i];
            long long ans = 0;

            while(num){

                int dig = num % 10;
                ans += dig;
                num = num/10;
                
            }

            arr.push_back(ans);
            
        }

        return arr;
        
    }
    
    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        vector<int> arr;
        sum(nums, arr);

        unordered_map<int, long long> mpp;
        long long cnt = 0;

        for(int j = 0; j < n; j++){

            if(j-d >= 0) mpp[arr[j-d]]++;

            cnt += mpp[arr[j]];
            
        }

        return cnt;
        
    }
};
