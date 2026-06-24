/*
Problem: 3699. Count the Number of ZigZag Arrays
Difficulty: Hard

Approach:
- Let up[v] represent the number of ZigZag arrays ending at value v
  where the last step was increasing.
- Let down[v] represent the number of ZigZag arrays ending at value v
  where the last step was decreasing.
- Use prefix sums to efficiently compute transitions:
    up[v] = sum of down[x] for x < v
    down[v] = sum of up[x] for x > v
- Reuse buffers and swap vectors after each iteration to avoid
  unnecessary allocations.
- Sum all valid ending states after processing n positions.

Time Complexity: O(n * m)
Space Complexity: O(m)

where m = r - l + 1.

Author: Nithish K
*/
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        const long long MOD = 1e9 + 7;
        int m = r - l + 1;
        
        // Allocate all buffers ONCE outside the loop
        vector<long long> prevUp(m, 1), prevDown(m, 1);
        vector<long long> curUp(m), curDown(m);
        vector<long long> prefixDown(m), prefixUp(m);
        
        for (int i = 2; i <= n; i++) {
            // build prefix sums in-place (reused buffers)
            prefixDown[0] = prevDown[0] % MOD;
            prefixUp[0] = prevUp[0] % MOD;
            for (int v = 1; v < m; v++) {
                prefixDown[v] = (prefixDown[v - 1] + prevDown[v]) % MOD;
                prefixUp[v] = (prefixUp[v - 1] + prevUp[v]) % MOD;
            }
            long long totalUp = prefixUp[m - 1];
            
            // curUp[v] = sum_{v' < v} prevDown[v']
            curUp[0] = 0;
            for (int v = 1; v < m; v++) {
                curUp[v] = prefixDown[v - 1];
            }
            
            // curDown[v] = sum_{v' > v} prevUp[v'] = totalUp - prefixUp[v]
            for (int v = 0; v < m; v++) {
                curDown[v] = ((totalUp - prefixUp[v]) % MOD + MOD) % MOD;
            }
            
            // swap instead of move+realloc — keeps existing buffers alive, no allocation
            swap(prevUp, curUp);
            swap(prevDown, curDown);
        }
        
        long long ans = 0;
        for (int v = 0; v < m; v++) {
            ans = (ans + prevUp[v] + prevDown[v]) % MOD;
        }
        
        return (int)ans;
    }
};
