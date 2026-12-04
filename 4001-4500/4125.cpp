class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        unordered_set<int> st(nums.begin(),nums.end());
        
        for(auto &z:st){
            int num=0;
            int x=z;
            while(x){
                num = 10*num + (x%10);
                x/=10;
            }
            if(!st.count(num)) return z;
        }
        return -1;
    }
};
