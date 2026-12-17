
class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int m = grid.size(), n = grid[0].size();

        queue<pair<int, int>> q;
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        
        for(int j=0; j<n; j++) if(grid[0][j] & 1){q.push({0, j}); visited[0][j] = true;}
        for(int j=0; j<n; j++)if(grid[m-1][j] & 4){q.push({m-1, j});visited[m-1][j] = true;}
        for(int i=0; i<m; i++) if(grid[i][0] & 8){ q.push({i, 0}); visited[i][0] = true;}
        for(int i=0; i<m; i++)if(grid[i][n-1] & 2){q.push({i, n-1});visited[i][n-1] = true;}

        int count = 0;
        bool found = false;

        while(!q.empty()){
            if(found) break;
            int size = q.size();
            count++;
            while(size > 0){
                int i = q.front().first, j = q.front().second;
                q.pop();

                if(i == target[0] && j == target[1]){found = true; break;}

                if((grid[i][j] & 1) && i-1 >=0 && !visited[i-1][j]){
                    q.push({i-1, j});
                    visited[i-1][j] = true;
                }

                if((grid[i][j] & 2) && j+1 < n && !visited[i][j+1]){
                    q.push({i, j+1});
                    visited[i][j+1] = true;
                }

                if((grid[i][j] & 4) && i+1 < m && !visited[i+1][j]){
                    q.push({i+1, j});
                    visited[i+1][j] = true;
                }

                if((grid[i][j] & 8) && j-1 >= 0 && !visited[i][j-1]){
                    q.push({i, j-1});
                    visited[i][j-1] = true;
                }

                size--;
            }
        }
        if(found) return count;
        return -1;
    }
};
