/*
Problem: 3700. Number of ZigZag Arrays II
Difficulty: Hard

Approach:
- Model each state as (last value, last comparison direction).
- Build a transition matrix between states.
- Use Matrix Exponentiation to compute transitions efficiently.
- Multiply the resulting matrix with the base state vector.
- Sum all valid ending states.

Time Complexity: O((2m)^3 * log n)
Space Complexity: O((2m)^2)

Author: Nithish K
*/

class Solution {
class Solution {
public:
    static const long long MOD = 1000000007;
    
    vector<vector<long long>> multiply(const vector<vector<long long>>& A,
                                        const vector<vector<long long>>& B) {
        int n = A.size();
        vector<vector<long long>> C(n, vector<long long>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++) {
                if (A[i][k] == 0) continue;
                long long a = A[i][k];
                for (int j = 0; j < n; j++) {
                    C[i][j] = (C[i][j] + a * B[k][j]) % MOD;
                }
            }
        }
        return C;
    }
    
    vector<vector<long long>> matpow(vector<vector<long long>> M, long long p) {
        int n = M.size();
        vector<vector<long long>> R(n, vector<long long>(n, 0));
        for (int i = 0; i < n; i++) R[i][i] = 1;
        while (p > 0) {
            if (p & 1) R = multiply(R, M);
            M = multiply(M, M);
            p >>= 1;
        }
        return R;
    }
    
    int zigZagArrays(int n, int l, int r) {
        int m = r - l + 1;
        int size = 2 * m; // [0..m-1] = "last step UP" states, [m..2m-1] = "last step DOWN" states
        vector<vector<long long>> M(size, vector<long long>(size, 0));
        
        for (int w = 0; w < m; w++) {
            for (int v = 0; v < w; v++) M[w][m + v] = 1;       // U_new[w] += D[v], v<w
            for (int v = w + 1; v < m; v++) M[m + w][v] = 1;   // D_new[w] += U[v], v>w
        }
        
        vector<long long> f0(size, 0);
        for (int w = 0; w < m; w++) {
            f0[w]     = w;            // U at length 2
            f0[m + w] = m - 1 - w;    // D at length 2
        }
        
        long long p = (long long)n - 2;
        vector<vector<long long>> Mp = matpow(M, p);
        
        long long ans = 0;
        for (int i = 0; i < size; i++) {
            long long val = 0;
            for (int j = 0; j < size; j++) {
                val = (val + Mp[i][j] * f0[j]) % MOD;
            }
            ans = (ans + val) % MOD;
        }
        return (int) ans;
    }
};
