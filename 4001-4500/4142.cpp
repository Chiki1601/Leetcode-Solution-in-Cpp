class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        int n = s.length();
        int m = queries.size();

        int mp[26][26];
        memset(mp, -1, sizeof(mp));

        for (char ch1 = 'a'; ch1 <= 'z'; ch1++) {
            for (char ch2 = ch1; ch2 <= 'z'; ch2++) {
                int count = 0;
                vector<int> v(n, 0);
                vector<int> freq(26, 0);
                for (int i = 0; i < n; i++) {
                    if (s[i] >= ch1 && s[i] <= ch2) {
                        freq[s[i] - 'a']++;
                    }
                }
                vector<int> freq1(26, 0);
                int c1 = 0;
                int c2 = 0;
                for (int j = 0; j < 26; j++) {
                    if (freq[j] > 0) {
                        c2++;
                    }
                }
                int ind = -1;

                for (int i = 0; i < n; i++) {

                    if (s[i] >= ch1 && s[i] <= ch2) {
                        if (freq1[s[i] - 'a'] == 0) {
                            c1++;
                        }
                        freq1[s[i] - 'a']++;

                        if (freq[s[i] - 'a'] - freq1[s[i] - 'a'] == 0) {
                            c2--;
                        }
                    }

                    if (c1 == c2) {
                        ind = i;
                        break;
                    }
                }
                mp[ch1 - 'a'][ch2 - 'a'] = ind;
            }
        }
        vector<int> ans(m);
        for (int i = 0; i < m; i++) {
            int ch1 = queries[i][0] - 'a';
            int ch2 = queries[i][1] - 'a';

            ans[i] = mp[ch1][ch2];
        }
        return ans;
    }
};
