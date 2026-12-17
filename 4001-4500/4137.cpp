class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
        const int n = nums.size();

        auto encrypt = [&](vector<int>digits) {
            int num = 0;
            for(auto d:digits) {
                num = num*10+d;
            }

            return num;
        };

        auto decrypt = [&](int num) {
            vector<int>digits;

            for(int i=0;i<n;i++) {
                digits.push_back(num%10);
                num /= 10;
            }

            reverse(digits.begin(), digits.end());

            return digits;
        };

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>q;
        unordered_map<int, int>min_cost;
        unordered_map<int, bool>vis;

        q.push({0, encrypt(nums)});
        min_cost[encrypt(nums)] = 0;

        while(!q.empty()) {
            auto [_, cur_num] = q.top();
            q.pop();

            if(vis[cur_num]) continue;
            vis[cur_num] = true;
            
            vector<int> cur = decrypt(cur_num);

            for(int i=0;i<pre.size();i++) {
                vector<int>ncur = cur;
                reverse(ncur.begin(), ncur.begin()+pre[i]);

                int next_num = encrypt(ncur);
                if(min_cost.find(next_num) == min_cost.end() or min_cost[next_num] > min_cost[cur_num]+cost[i]) {
                    min_cost[next_num] = min_cost[cur_num]+cost[i];
                    q.push({min_cost[next_num], next_num});
                }
            }
        }

        sort(nums.begin(), nums.end());
        int target = encrypt(nums);

        if(min_cost.find(target) == min_cost.end()) return -1;
        
        return min_cost[target];
    }
};
