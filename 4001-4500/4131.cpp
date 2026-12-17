class Solution {
public:

    void decrypt(string& t,string& ans){
        string temp = "";

        int i=0;
        int n = t.length();
        while(i < n && t[i] != '#'){
            temp.push_back(t[i]);
            i++;
        }
        int count = 0;
        string c = "";
        for(int j=i+1;j<n;j++){
            c.push_back(t[j]);
        }
        count = stoi(c);
        count = count%26;
        for(char ch : temp){
            int ncount = count;
            while(ncount > 0){
                if(ch == 'a'){
                    ch = 'z';
                }else{
                    ch --;
                }
                ncount--;
            }
            ans.push_back(ch);
        }
        ans.push_back(' ');
    }
    
    string decryptMessage(string s) {
        string ans = "";
        s += " ";
        int n = s.length();
        string temp = "";
        for(int i=0;i<n;i++){
             if(s[i] == ' '){
                 decrypt(temp,ans);
                 temp = "";
             }else{
               temp += s[i];  
             }
        }
        ans.pop_back();
        return ans;
    }
};
