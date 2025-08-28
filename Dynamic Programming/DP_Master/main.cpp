/*

Dynamic Programming (DP) is one of the most powerful techniques in competitive programming.
    it helps solve problems that seem exponential at first glance in polynomial time.

Let's Begin with the Roadmap:
  Step 1: Understand the DP Core Ideas
    Overlapping Subproblems
    Optimal Substructure
    Memoization (Top-Down - Recursivly) vs. Tabulation (Bottom-Up - Iteratively)
    State Definition and Transition

  Step 2: Classic Problems to Learn DP
    We'll go problem by problem, starting from basics to advanced:
    Fibonacci Sequence (Introduction to Memoization & Tabulation)
    Maximum Path Sum
    0/1 Knapsack Problem
    Coin Change (Min/Count Ways)
    Longest Common Subsequence (LCS)
    Edit Distance
    Subset Sum / Partition
    DP on Trees / Graphs
    Digit DP
    Bitmask DP

    Optimization Techniques:
        Slope Trick, Convex Hull Trick, Divide & Conquer DP, Knuth Optimization

*/

// *************************************************************************************************************
// -------------------------------------------------------------------------------------------------------------

//// DP Fibonacci Series ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX_Fib = 100;
//int dp_fib[MAX_Fib], mem_fib[MAX_Fib];
//
//// DP Memoized (Top-Down / Recursive) Fibonacci ??
//int Memoized_Fibonacci (int n)
//{
//    if (n <= 1)
//        return 1;
//
//    if (mem_fib[n] != -1)
//        return mem_fib[n];
//
//    return mem_fib[n] = Memoized_Fibonacci(n - 1) + Memoized_Fibonacci(n - 2);
//}
//
//// DP Tabulated (Bottom-Up / Iterative) Fibonacci ??
//int Tabulated_Fibonacci (int n)
//{
//    dp_fib[0] = dp_fib[1] = 1;
//
//    for (int i = 2; i <= n; ++i)
//        dp_fib[i] = dp_fib[i - 1] + dp_fib[i - 2];
//
//    return dp_fib[n];
//}
//
//int main()
//{
//    memset(mem_fib, -1, sizeof(mem_fib));
//
//    int n;
//    cin >> n;
//
//    cout << "Memoization DP Fibonacci => " << Memoized_Fibonacci(n) << endl;
//    cout << "Tabulation DP Fibonacci => " << Tabulated_Fibonacci(n) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Max Path Sum ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
///*
//
//Given grid of positive numbers, Start from 0, 0 and end at n, n.
//Move only to right and down - find path with sum of numbers is maximum.
//
//15
//24
//
//512
//678
//149
//
//What paths there" 51289, 51789, 51749, 56789, 56749, 56149 ..
//				  It is like: 5 { 1 {289, 789, 749}, 6{789, 749, 149} }
//
//				  In other words, 5 needs answer of 1 and of 6 to maximize over them.
//*/
//
//const int MAX = 100;
//int grid[MAX][MAX];
//int dp_grid[MAX][MAX], mem_grid[MAX][MAX];
//int n;
//
//bool Valid(int i, int j) {
//    return i >= 0 && i < n && j >= 0 && j < n;
//}
//
//int R_MaxPathSum (int r, int c)
//{
//    if (!Valid(r, c)) { return 0; }
//
//    if (r == n - 1 && c == n - 1)
//        return grid[r][c];
//
//    int path1 = R_MaxPathSum(r + 1, c); // Down
//    int path2 = R_MaxPathSum(r, c + 1); // Right
//
//    return grid[r][c] + max(path1, path2);
//}
//
//
//int Memoized_MaxPathSum (int r, int c)
//{
//    if (!Valid(r, c)) { return 0; }
//
//    // Handle Base cases
//    if (r == n - 1 && c == n - 1)
//        return grid[r][c];
//
//    // check if visited before
//    if (mem_grid[r][c] != -1)
//        return mem_grid[r][c];
//
//    int path1 = Memoized_MaxPathSum(r + 1, c); // Down
//    int path2 = Memoized_MaxPathSum(r, c + 1); // Right
//
//    return mem_grid[r][c] = grid[r][c] + max(path1, path2);
//}
//
//int Tabulated_MaxPathSum (int r, int c)
//{
//    // Start from bottom-right and go backward
//    for (int i = n - 1; i >= r; --i) {
//        for (int j = n - 1; j >= c; --j) {
//            if (!Valid(i, j)) {
//                dp_grid[i][j] = 0;
//                continue;
//            }
//
//            if (i == n - 1 && j == n - 1)
//                dp_grid[i][j] = grid[i][j];
//            else {
//                int down = (i + 1 < n) ? dp_grid[i + 1][j] : 0;
//                int right = (j + 1 < n) ? dp_grid[i][j + 1] : 0;
//
//                dp_grid[i][j] = grid[i][j] + max(down, right);
//            }
//        }
//    }
//
//    return dp_grid[r][c];  // Maximum path sum from (r, c) to (n-1, n-1)
//}
//
//int main ()
//{
//    memset(mem_grid, -1, sizeof(mem_grid));
//
//    cin >> n;
//
//    for (int i = 0; i < n; ++i)
//        for (int j = 0; j < n; ++j)
//            cin >> grid[i][j];
//
//    int r, c;
//    cin >> r >> c;
//
//    cout << "Recursive Max Path Sum For " << r << ", " << c << " => " << R_MaxPathSum(r, c) << endl;
//    cout << "Memoized DP Max Path Sum For " << r << ", " << c << " => " << Memoized_MaxPathSum(r, c) << endl;
//    cout << "Tabulated DP Max Path Sum For " << r << ", " << c << " => " << Tabulated_MaxPathSum(r, c) << endl;
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// RGB Houses -> TopCoder-6680

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX = 21;
//const int OO = (int)1e6;
//int R[MAX], G[MAX], B[MAX];
//int n;
//
//int dp_mem[MAX][4];
//
//int minCost (int i, int lastColor)
//{
//    // Base Case ??
//    if (i == n) { return 0; }
//
//    int &ret = dp_mem[i][lastColor];
//
//    if (ret != -1)
//        return ret;
//
//    ret = OO;
//
//    if (lastColor != 0)
//        ret = min(ret, R[i] + minCost(i + 1, 0));
//
//    if (lastColor != 1)
//        ret = min(ret, G[i] + minCost(i + 1, 1));
//
//    if (lastColor != 2)
//        ret = min(ret, B[i] + minCost(i + 1, 2));
//
//    return ret;
//}
//
//class RGBStreet {
//public:
//
//    int estimateCost (vector<string> houses) {
//        n = houses.size();
//
//        for (int i = 0; i < n; ++i) {
//            istringstream iss(houses[i]);
//            iss >> R[i] >> G[i] >> B[i];
//        }
//
//        memset(dp_mem, -1, sizeof(dp_mem));
//
//        return minCost(0, 3);
//    }
//
//};
//
//int main ()
//{
//    RGBStreet solver;
//    vector<string> user_houses;
//    string line;
//
//    // Read input until EOF or empty line
//    while (getline(cin, line)) {
//        if (line.empty()) break;
//        user_houses.push_back(line);
//    }
//
//    cout << solver.estimateCost(user_houses) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Maximal Product -> Top Coder ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//int maxK;
//long long dp_mem[21][101];
//
//long long maxProduct (int k, int rem)
//{
//    // Base Case ??
//    if (rem == 0) {
//        if (k == maxK)
//            return 1;
//
//        return 0;
//    }
//
//    long long &ret = dp_mem[k][rem];
//
//    if (ret != -1) { return ret; }
//
//    ret = 0;
//
//    for (int i = 1; i <= rem; ++i) {
//        long long sol = maxProduct(k + 1, rem - i) * i;
//        if (sol > 0) {
//            ret = max(ret, sol);
//        } else {
//            if (k + 1 == maxK && rem - i == 0) {
//                ret = max(ret, 1LL * i);
//            }
//        }
//    }
//
//    return ret;
//}
//
//class MaximalProduct {
//public:
//    long long maximalProduct (int x, int k)
//    {
//        maxK = k;
//
//        memset(dp_mem, -1, sizeof(dp_mem));
//
//        return maxProduct(0, x);
//    }
//};
//
//
//int main ()
//{
//    MaximalProduct solver;
//
//    int x, k;
//    cin >> x >> k;
//
//    cout << solver.maximalProduct(x, k);
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Longest Increasing Subsequence LIS ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX = 1001;
//int arr[MAX];
//int mem_dp[MAX][MAX];
//int n;
//
//int Memoized_LIS (int i, int prevIndex)
//{
//    if (i == n)
//        return 0;
//
//    int &ret = mem_dp[i][prevIndex + 1];
//
//    if (ret != -1) { return ret; }
//
//    // Option 1: skip current element
//    int take = 0;
//    int skip = Memoized_LIS(i + 1, prevIndex);
//
//    // Option 2: take current element if it's increasing
//    if (prevIndex == -1 || arr[i] > arr[prevIndex])
//        take = 1 + Memoized_LIS(i + 1, i);
//
//    return ret = max(skip, take);
//}
//
//int Tabulated_LIS (const int arr_tab[MAX], int n)
//{
//    if (n == 0) { return 0; }
//
//    vector<int> tab_dp(n, 1);
//
//    for (int i = 1; i < n; ++i)         // Iterate from the second element
//        for (int j = 0; j < i; ++j)     // Look at all elements before current 'i'
//            // If arr_tab[i] can extend the LIS ending at arr_tab[j]
//            if (arr_tab[i] > arr_tab[j])
//                tab_dp[i] = max(tab_dp[i], tab_dp[j] + 1);
//
//    return *max_element(tab_dp.begin(), tab_dp.end());
//}

/*

O(n log n) Longest Increasing Subsequence (LIS)
  Idea:
    We use a clever greedy + binary search approach (known as Patience Sorting):

  We maintain a list tail where:
    tail[i] = the smallest possible tail of an increasing subsequence of length i+1.

  For each element x in the array:
    Use lower_bound (binary search) to find where x can go in tail.
    If x is greater than all tails, it extends LIS.
    If it replaces an element, we get a smaller tail, increasing chances of longer LIS later.

*/

//vector<int> LIS_Reconstruct (const int arr[MAX], int n)
//{
//    if (n == 0)
//        return vector<int>();
//
//    vector<int> tail;                // tail[i] is the last value of LIS of length i+1
//    vector<int> tail_indices(n);    // tail_indices[i] stores the index of arr in LIS
//    vector<int> prev(n, -1);        // prev[i] to reconstruct the path
//
//    for (int i = 0; i < n; ++i) {
//        int pos = lower_bound(tail.begin(), tail.end(), arr[i]) - tail.begin();
//
//        if (pos == tail.size())
//            tail.push_back(arr[i]);
//        else
//            tail[pos] = arr[i];
//
//        tail_indices[pos] = i;
//        if (pos > 0)
//            prev[i] = tail_indices[pos - 1];
//    }
//
//    // Reconstruct LIS by backtracking using prev[]
//    vector<int> lis;
//    int index = tail_indices[tail.size() - 1];
//
//    while (index != -1) {
//        lis.push_back(arr[index]);
//        index = prev[index];
//    }
//
//    reverse(lis.begin(), lis.end());
//
//    return lis;
//}
//
//int main ()
//{
//    memset(mem_dp, -1, sizeof(mem_dp));
//
//    cin >> n;
//
//    for (int i = 0; i < n; ++i)
//        cin >> arr[i];
//
//    cout << "Memoized LIS Length -> " << Memoized_LIS(0, -1) << endl;
//
//    cout << "Tabulated LIS Length -> " << Tabulated_LIS(arr, n) << endl;
//
//    vector<int> lis = LIS_Reconstruct(arr, n);
//
//    cout << "LIS Sequence => ";
//    for (auto s : lis)
//        cout << s << " ";
//    cout << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Longest Common Subsequence LCS ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX = 1001;
//int mem_dp[MAX][MAX];
//string A, B;
//
//int Memoized_LCS (int i, int j)
//{
//    if (i == A.size() || j == B.size())
//        return 0;
//
//    int &ret = mem_dp[i][j];
//
//    if (ret != -1) { return ret; }
//
//    if (A[i] == B[j]) {
//        ret = 1 + Memoized_LCS(i + 1, j + 1);
//    }
//    else {
//        int choice1 = Memoized_LCS(i + 1, j);
//        int choice2 = Memoized_LCS(i, j + 1);
//
//        ret =  max(choice1, choice2);
//    }
//
//    return ret;
//}
//
//int Tabulated_LCS (string A, string B)
//{
//    int n = A.size(), m = B.size();
//    vector<vector<int>> tab_dp (n + 1, vector<int>(m + 1, 0));
//
//    for (int i = n - 1; i >= 0; --i) {
//        for (int j = m - 1; j >= 0; --j) {
//            if (A[i] == B[j])
//                tab_dp[i][j] = 1 + tab_dp[i + 1][j + 1];
//            else
//                tab_dp[i][j] = max(tab_dp[i+1][j], tab_dp[i][j+1]);
//        }
//    }
//
//    return tab_dp[0][0];
//}
//
//string BuildLCS ()
//{
//    string lcs = "";
//    int i = 0, j = 0;
//
//    while (i < A.size() && j < B.size()) {
//        if (A[i] == B[j]) {
//            lcs += A[i];
//            ++i, ++j;
//        }
//        else if (mem_dp[i+1][j] >= mem_dp[i][j+1])
//            ++i;
//        else
//            ++j;
//    }
//
//    return lcs;
//}
//
//int main ()
//{
//    memset(mem_dp, -1, sizeof(mem_dp));
//    cin >> A >> B;
//
//    cout << "Memoized LCS Length -> " << Memoized_LCS(0, 0) << endl;
//
//    cout << BuildLCS() << endl;
//
//    cout << "Tabulated LCS Length -> " << Tabulated_LCS(A, B) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// 0/1 Knapsack Problem ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAXN = 1005;
//int mem_dp[MAXN][MAXN];
//int weights[MAXN], benefit[MAXN];
//int n, W;
//
//int Memoized_Knapsack (int i, int w)
//{
//    if (i == n || w == 0)
//        return 0;
//
//    int &ret = mem_dp[i][w];
//
//    if (ret != -1) { return ret; }
//
//    // Don't take item as The Weight of it Exceeded ??
//    if (weights[i] > w)
//        return ret = Memoized_Knapsack(i + 1, w);
//
//
//    return ret = max(
//        Memoized_Knapsack(i + 1, w),                                 // Don't take item
//                            //     Updated Weight ??
//        benefit[i] + Memoized_Knapsack(i + 1, w - weights[i])        // Take item
//    );
//}
//
//int Tabulated_Knapsack(int n, int W, const int wt[MAXN], const int val[MAXN])
//{
//    vector<vector<int>> tab_dp(n+1, vector<int>(W+1, 0));
//
//    for (int i = 1; i <= n; ++i) {
//        for (int w = 0; w <= W; ++w) {
//            if (weights[i - 1] <= w)
//                tab_dp[i][w] = max(tab_dp[i-1][w], benefit[i-1] + tab_dp[i-1][w - weights[i - 1]]);
//            else
//                tab_dp[i][w] = tab_dp[i - 1][w];
//        }
//    }
//
//    return tab_dp[n][W];
//}
//
//int main ()
//{
//    memset(mem_dp, -1, sizeof(mem_dp));
//
//    cin >> n >> W;
//
//    for (int i = 0; i < n; ++i) cin >> weights[i];
//    for (int i = 0; i < n; ++i) cin >> benefit[i];
//
//    cout << "Memoized Knapsack Benefit -> " << Memoized_Knapsack(0, W) << endl;
//
//    cout << "Tabulated Knapsack Benefit -> " << Tabulated_Knapsack(n, W, weights, benefit) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=83

//#include <bits/stdc++.h>
//
//typedef long long ll;
//
//using namespace std;
//
//const double EPS = (1e-7);
//
//const int MAX_COINS = 30000 + 1;
//const int COINS = 11;
//
//// New Zealand currency in cents
//int coins[COINS] = {
//    5, 10, 20, 50, 100, 200,     // 5c to $2
//    500, 1000, 2000, 5000, 10000 // $5 to $100
//};
//
//// DP array with rolling table optimization (2 rows)
//ll mem[2][MAX_COINS];
//
//
//int main ()
//{
//    int p = 0;
//    mem[p][0] = mem[!p][0] = 1;
//
//
//    // swap loops: Doesn't affect correctness
//    // Now we depend only on the last accumulative coin. So we can enhance memory
//    // This is called rolling table technique
//    for (int j = 0; j < COINS; ++j) {
//        p = !p;
//
//        for (int coin = coins[0]; coin < MAX_COINS; coin += 5)
//        {
//            mem[p][coin] = 0; // avoid last iterations calculations
//
//            if(j)
//                mem[p][coin] = mem[!p][coin];
//
//            if(coin-coins[j] >= 0)
//                mem[p][coin] += mem[p][coin-coins[j]];
//        }
//    }
//
//
//    double n;
//
//    while(cin >> n) {
//        int val = (int)(n*100 + EPS);
//
//        if(val == 0)
//          break;
//
//        cout << setiosflags(ios::fixed)
//             << setiosflags(ios::showpoint)
//             << setprecision(2)
//             << setw(6)
//             << n
//             << setw(17)
//             << mem[p][val]
//             << endl;
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Consecutive Range Style - Problem ICPC - 2675

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//// Method 1 ->
//
//const int MAX = 109;
//int memo[MAX][1001], cnt[MAX], price[MAX];
//int n;
//
//int ConsecutiveRange1 (int curIdx, int lastIdx)
//{
//    if (curIdx == n)
//        return 0;
//
//    int &ret = memo[curIdx][lastIdx];
//
//    if (ret != -1) { return ret; }
//
//    int sum = 10;
//    for (int i = lastIdx; i <= curIdx; ++i) // We use array accumulation to make this in O(1)
//        sum += cnt[i];
//
//    // Enough Interval
//    ret = ConsecutiveRange1(curIdx+1, curIdx+1) + sum * price[curIdx];
//
//    // Add me to current interval
//    if (curIdx != n - 1)   // As Long As Bigger Interval is possible
//        ret = min(ret, ConsecutiveRange1(curIdx+1, lastIdx));
//
//    return ret;
//}
//
//// Method 2
//
//// Note that: previousSum is - Inferenced Variable - and equals SumRange(i, j). Then we don't memoize it ?
//int ConsecutiveRange2 (int curIdx, int lastIdx, int previousSum = 0)
//{
//    if (curIdx == n) {
//        if (lastIdx != curIdx) // At end All groups Finished
//            return (int)1e9;
//        return 0;
//    }
//
//    int &ret = memo[curIdx][lastIdx];
//
//    if (ret != -1) { return ret; }
//
//    ret = ConsecutiveRange2(curIdx+1, curIdx+1, 0) + (previousSum + cnt[curIdx] + 10) * price[curIdx];
//
//    ret = min(ret, ConsecutiveRange2(curIdx+1, lastIdx, previousSum + cnt[curIdx]));
//
//    return ret;
//}
//
//// Method 3
//
//int memo3[MAX];
//
//int ConsecutiveRange3 (int i)  // Push Parameter j to loop. O(NM) time, O(N) Memory
//{
//    if (i == n) { return 0; }
//
//    int &ret = memo3[i];
//
//    if (ret != -1) { return ret; }
//
//    ret = INT_MAX;
//    int sum = 0;
//
//    for (int j = i; j < n; ++j) {  // What if i allowed only maximum to match i + 5 ??
//        sum += cnt[j];
//        ret = min(ret, (sum + 10) * price[j] + ConsecutiveRange3(j + 1));
//    }
//
//    return ret;
//}
//
//
//
//int main ()
//{
//    int T;
//
//    cin >> T;
//
//    while (T--) {
//        cin >> n;
//
//        for (int i = 0; i < n; ++i)
//            cin >> cnt[i] >> price[i];
//
//        memset(memo, -1, sizeof(memo));
//        memset(memo3, -1, n*sizeof(int));
//
////        cout << ConsecutiveRange1(0, 0) << endl;
////        cout << ConsecutiveRange2(0, 0) << endl;
//        cout << ConsecutiveRange3(0) << endl;
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Nested Range Style -> Topcoder - 11781

//#include <bits/stdc++.h>
//
//using namespace std;
//
//vector<int> weight;
//
//const int MAX = 101;
//int memo[MAX][MAX];
//
//int NestedRange (int i, int j)
//{
//    // Not Valid Only 2 Elements or Less ??
//    if (j - i + 1 <= 2) { return 0; }
//
//    if (j - i + 1 == 3) { return weight[i] * weight[j]; }
//
//    int &ret = memo[i][j];
//
//    if (ret != -1) { return ret; }
//
//    ret = 0;
//
//    for (int k = i+1; k < j; ++k)
//        ret = max(ret, NestedRange(i, k) + NestedRange(k, j) + weight[i] * weight[j]);
//
//    return ret;
//}
//
//int main ()
//{
//    int T;
//    cin >> T;
//
//    while (T--) {
//        int n;
//        cin >> n;
//
//        weight.resize(n);
//
//        for (int i = 0; i < n; ++i)
//            cin >> weight[i];
//
//        memset(memo, -1, sizeof(memo));
//
//        cout << NestedRange(0, n-1);
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Cutting Stick Problem -> 1003-TLE

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX = 1002;
//bool arr[MAX];
//int dp[MAX][MAX];
//
//int Cut (int s, int e) // What is the minimum cost stick from (s = start , e=end)
//{
//    if (s == e) { return 0; }
//
//    if (dp[s][e] != -1)
//        return dp[s][e];
//
//    int best = 1e7;
//
//    for (int i = s; i < e; ++i)
//        if (arr[i])
//            best = min(best, Cut(s, i) + Cut(i+1, e) + (e - s + 1));
//
//    if (best == 1e7) { best = 0; }
//
//    return dp[s][e] = best;
//}
//
//int main ()
//{
//    int c, l, n;
//
//    while (cin >> l && l) {
//        memset(dp, -1, sizeof(dp));
//        memset(arr, 0, sizeof(arr));
//
//        cin >> n;
//
//        for (int i = 1; i <= n; ++i) {
//            cin >> c;
//
//            arr[c] = 1;
//        }
//
//        cout << "Minimum Cutting Is -> ";
//        cout << Cut(1, l) << endl;
//    }
//
//    return 0;
//}

// -----------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX = 1002;
//
//int arr[MAX];
//int dp[MAX][MAX];
//
//// Preserve Time ??
//int Cut2(int s, int e, int is, int ie) {
//    if (is > ie) {
//        return 0;
//    }
//
//    if (dp[is][ie] != -1) {
//        return dp[is][ie];
//    }
//
//    int best = INT_MAX;
//
//    int current_segment_length_cost = (e - s + 1);
//
//    for (int i = is; i <= ie; ++i) {
//        int c = arr[i];
//
//        int cost_left = Cut2(s, c, is, i - 1);
//
//        int cost_right = Cut2(c + 1, e, i + 1, ie);
//
//        best = min(best, cost_left + cost_right + current_segment_length_cost);
//    }
//
//    return dp[is][ie] = best;
//}
//
//int main() {
//    int l;
//    int n;
//
//    while (cin >> l && l) {
//        memset(dp, -1, sizeof(dp));
//
//        cin >> n;
//
//        arr[0] = 0;
//        for (int i = 1; i <= n; ++i) {
//            cin >> arr[i];
//        }
//        arr[n + 1] = l;
//
//        cout << "The minimum cutting cost is -> ";
//        cout << Cut2(1, l, 1, n) << endl;
//    }
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// General Range Problem String to Palindrome ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//string A;
//const int MAX = 1009;
//int memo[MAX][MAX];
//
//int StringToPalindrome (int i, int j)
//{
//    if (i >= j) { return 0; }
//
//    int &ret = memo[i][j];
//
//    if (ret != -1) { return ret; }
//
//    ret = StringToPalindrome(i+1, j-1) + (A[i] != A[j]);
//    ret = min(ret, StringToPalindrome(i+1, j) + 1);
//    ret = min(ret, StringToPalindrome(i, j-1) + 1);
//}
//
//// The above method may gave Stack Overflow problem so to solve ???
//
//struct state {
//    int i, j;
//    bool isProcessed;
//    state(int i, int j) : i(i), j(j), isProcessed(0) {}
//};
//
//int StringToPalindrome2 (int i, int j)
//{
//    stack<state> st;
//    state cur = state(i, j);
//    st.push(cur);
//
//    while (!st.empty()) {
//        cur = st.top(); st.pop();
//
//        i = cur.i, j = cur.j;
//
//        // Base Case Handling ??
//        if (memo[i][j] == -1) {
//            if (i >= j) { memo[i][j] = 0; }
//
//            else if (!cur.isProcessed) {
//                // Push again to be processed later
//                cur.isProcessed = 1;
//                st.push(cur);
//
//                // Push my Sub-State
//                st.push(state(i+1, j-1));
//                st.push(state(i+1, j));
//                st.push(state(i, j-1));
//            } else { // Evaluate
//                memo[i][j] = min(memo[i+1][j-1] + (A[i] != A[j]), min(memo[i][j-1] + 1, memo[i+1][j] + 1));
//            }
//        }
//    }
//
//    return memo[cur.i][cur.j];
//}
//
//int main ()
//{
//    int num;
//    cin >> num;
//
//    for (int i = 1; i <= num; ++i) {
//        cin >> A;
//
//        memset(memo, -1, sizeof(memo));
//
////        cout << "Case " << i << ": " << StringToPalindrome(0, (int)A.size() - 1) << endl;
//        cout << "Case " << i << ": " << StringToPalindrome2(0, (int)A.size() - 1) << endl;
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Counting Problems -> Again Palindrome UVA - 10617 ??

//#include <bits/stdc++.h>
//typedef long long ll;
//
//using namespace std;
//
//string str;
//ll memo[100][100];
//
//ll CountPalindrome (int i, int j)
//{
//    if (i == j) { return 1; }
//    if (i+1 == j) { return 2 + (str[i] == str[j]); }
//
//    ll &ret = memo[i][j];
//    if (ret != -1) return ret;
//
//    ret = 0;
//
//    if (str[i] == str[j])
//        ret += CountPalindrome(i+1, j-1) + 1;
//
//    ret += CountPalindrome(i+1, j);
//    ret += CountPalindrome(i, j-1);
//    ret -= CountPalindrome(i+1, j-1);
//
//    return ret;
//}
//
////int main ()
////{
////    int T;
////    cin >> T;
////
////    while (T--) {
////        cin >> str;
////
////        memset(memo, -1, sizeof(memo));
////
////        cout << CountPalindrome(0, (int)str.size() - 1) << endl;
////    }
////
////    return 0;
////}
//
//long long A[61][61];
//
///*
// * For i<=j, A[i,j] will hold the number of palindromes
// * that can be formed from the substring a[i..j] by
// * crossing out some characters, considering empty as pal
// */
//
//// Tabulated DP ???
//
//int main ()
//{
//    int n;
//    char a[100];
//
//    cin >> n;
//
//    while (n--) {
//        cin >> a;
//
//        int m = strlen(a);
//
//        for (int j = 0; j < m; ++j)
//            A[j][j] = 2;  // 1 For Char, 1 For Empty String
//
//        for (int len = 2; len <= m; ++len) {
//            for (int i = 0; i <= m - len; ++i) {
//                int j = i + len - 1;
//
//                if (j == i + 1) { // Undefined in Base Case ?
//                    if (a[i] == a[j]) { A[i][j] = 4; }                  // Like aa
//                    else { A[i][j] = 3; }                               // Like ab
//                }
//                else if (a[i] == a[j])
//                    A[i][j] = A[i+1][j] + A[i][j-1];                    // Like aba
//                else
//                    A[i][j] = A[i+1][j] + A[i][j-1] - A[i+1][j-1];      // Like abc
//            }
//        }
//
//        cout << A[0][m-1] - 1 << endl; // -1 For Removing Empty
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// String Distance and Transform Process ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//string str1, str2;
//
//const int MAX = 100;
//int memo[MAX][MAX];
//
//int EditDistance (int i, int j)
//{
//    if (i == str1.size())
//        return str2.size() - j;    // Add From str2
//
//    if (j == str2.size())
//        return str1.size() - i;    // Delete Them
//
//    int &ret = memo[i][j];
//
//    if (ret != -1) { return ret; }
//
//    if (str1[i] == str2[j])
//        return ret = EditDistance(i+1, j+1);
//
//    int choice1 = 1 + EditDistance(i, j+1);      // Add str2[j] Before str1[i]
//    int choice2 = 1 + EditDistance(i+1, j);      // Remove str1[i]
//    int choice3 = 1 + EditDistance(i+1, j+1);    // Replace str1[i] = str2[j]
//
//    return ret = min(choice1, min(choice2, choice3));
//}
//
//int idx = 0;
//int idxShift;
//void TraceOperations (int i, int j)
//{
//    if (i == str1.size()) {
//        int toAdd = str2.size() - j;
//
//        for (int k = 0; k < toAdd; ++k)
//            cout << ++idx << " Insert " << i + k + 1 + idxShift << "," << str2[j+k] << endl;
//
//        idxShift += toAdd;
//
//        return;
//    }
//
//    if (j == str2.size()) {
//        int toDelete = str1.size() - i;
//
//        for (int k = 0; k < toDelete; ++k) {
//            cout << ++idx << " Delete " << i + k + 1 + idxShift << endl;
//            --idxShift;
//        }
//
//        return;
//    }
//
//    if (str1[i] == str2[j]) {
//        TraceOperations(i + 1, j + 1);
//        return;
//    }
//
//    int choice1 = 1 + EditDistance(i, j+1);		// add str2[j] before str1[i]
//	int choice2 = 1 + EditDistance(i+1, j);		// remove str1[i]
//	int choice3 = 1 + EditDistance(i+1, j+1);	// replace str1[i] = str2[j];
//
//	// Let's see which choice was the correct one.
//	int optimal = EditDistance(i, j);
//
//	if(choice1 == optimal) {
//		cout << ++idx << " Insert " << i + 1 + idxShift << "," << str2[j] << endl;
//		++idxShift;
//		TraceOperations(i, j+1);
//	} else if(choice2 == optimal) {
//		cout << ++idx << " Delete " << i + 1 + idxShift << endl;
//		--idxShift;
//		TraceOperations(i+1, j);
//	} else {
//		cout << ++idx << " Replace " << i + 1 + idxShift << "," << str2[j] << endl;
//		TraceOperations(i+1, j+1);
//	}
//}
//
//
//int main ()
//{
//    string line = "";
//
//    while (getline(cin, str1) && getline(cin, str2)) {
//        if (str1 == "-1" || str2 == "-1") { break; }
//
//        line = "\n";
//
//        memset(memo, -1, sizeof(memo));
//        cout << EditDistance(0, 0) << endl;
//
//        idxShift = idx = 0;
//        TraceOperations(0, 0);
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Pebble Solitaire -> DP With BitMasks --- UVA-10651 ??

/*

Bitmask DP is useful when:
    - We need to represent a set of choices/items/states.
    - The total number of items is small (usually <= 20).
    - A bitmask (binary number) represents whether an item is included (1) or not (0).

*/

//#include <bits/stdc++.h>
//
//using namespace std;
//
//int SetBit (int num, int idx, int value=1)
//{
//    return (value) ? (num | (1 << idx)) : (num & ~(1 << idx));
//}
//
//int GetBit (int num, int idx)
//{
//    return ((num >> idx) & 1) == 1;
//}
//
//int CntBits (int num)
//{
//    int ret = 0;
//
//    while(num) {
//        if (num % 2) { ret++; }
//        num /= 2;
//    }
//
//    return ret;
//}
//
//int memo[1 << 12];  // 2^12 = 4096 possible board states (since 12 positions)
//
//int Best (int mask)
//{
//    int &ret = memo[mask];
//
//    if (ret != -1) { return memo[mask]; }
//
//    ret = 0;
//
//    for (int i = 0; i < 12 - 2; ++i) {
//        // Forward Move: oo- => --o
//        if (GetBit(mask, i) && GetBit(mask, i+1) && !GetBit(mask, i+2)) {
//            int tmask = mask;
//            tmask = SetBit(tmask, i+0, 0);   // Remove
//            tmask = SetBit(tmask, i+1, 0);   // Remove
//            tmask = SetBit(tmask, i+2, 1);   // Place o
//            ret = max(ret, 1 + Best(tmask));
//        }
//
//        // Backward Move: -oo => o--
//        if (!GetBit(mask, i) && GetBit(mask, i+1) && GetBit(mask, i+2)) {
//            int tmask = mask;
//
//            tmask = SetBit(tmask, i+0, 1);   // Place o
//            tmask = SetBit(tmask, i+1, 0);   // Remove
//            tmask = SetBit(tmask, i+2, 0);   // Remove
//
//            ret = max(ret, 1 + Best(tmask));
//        }
//    }
//
//    return ret;
//}
//
//int main ()
//{
//    int T;
//    cin >> T;
//
//    while (T--) {
//        string line;
//        cin >> line;
//
//        int mask = 0, cnt = 0;
//
//        for (int i = 0; i < line.size(); ++i) {
//            if (line[i] == 'o') {
//                mask = SetBit(mask, i, 1);
//                cnt++;
//            }
//        }
//
//        memset(memo, -1, sizeof(memo));;
//        cout << cnt - Best(mask) << endl << flush;
//    }
//
//    return 0;
//}

// ---------- Other Method Using Built-in STL bitset ----------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//int memo[1 << 12];
//typedef bitset<12> MASK;
//
//int Best (MASK mask)
//{
//    int &ret = memo[mask.to_ulong()];
//
//    if (ret != -1) { return ret; }
//
//    ret = 0;
//
//    for (int i = 0; i < 12 - 2; ++i) {
//        if (mask[i] && mask[i+1] && !mask[i+2]) {
//            MASK tmask = mask;
//
//            tmask[i] = tmask[i+1] = 0, tmask[i+2] = 1;
//
//            ret = max(ret, 1 + Best(tmask));
//        }
//
//        if (!mask[i] && mask[i+1] && mask[i+2]) {
//            MASK tmask = mask;
//
//            tmask[i+1] = tmask[i+2] = 0, tmask[i] = 1;
//
//            ret = max(ret, 1 + Best(tmask));
//        }
//    }
//
//    return ret;
//}
//
//int main ()
//{
//    int T;
//    cin >> T;
//
//    while (T--) {
//        string line;
//        cin >> line;
//
//        MASK mask = 0;
//        int cnt = 0;
//
//        for (int i = 0; i < line.size(); ++i) {
//            if (line[i] == 'o') {
//                mask[i] = 1;
//                cnt++;
//            }
//        }
//
//        memset(memo, -1, sizeof(memo));
//
//        cout << cnt - Best(mask) << endl << flush;
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Antimatter Ray Clearcutting -> DP With BitMasks --- UVA-11008 ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX = 100;
//int n, m;
//int memo[1 << 17];
//
//int X[MAX], Y[MAX];
//int missedPoints[MAX][MAX];
//
//int SetBit (int num, int idx, int value=1)
//{
//    return (value) ? (num | (1 << idx)) : (num & ~(1 << idx));
//}
//
//int GetBit (int num, int idx)
//{
//    return ((num >> idx) & 1) == 1;
//}
//
//int CntBits (int num)
//{
//    int ret = 0;
//
//    while(num) {
//        if (num % 2) { ret++; }
//        num /= 2;
//    }
//
//    return ret;
//}
//
//int Best (int mask)
//{
//    if (n - CntBits(mask) >= m) { return 0; }
//    if (memo[mask] != -1) { return memo[mask]; }
//
//    vector<int> v;
//
//    for (int i = 0; i < n; ++i) {
//        if (GetBit(mask, i)) {
//            v.push_back(i);
//        }
//    }
//
//    int ret = INT_MAX;
//    for (int i = 0; i < v.size(); ++i) {
//        for (int j = i+1; j < v.size(); ++j) {
//            ret = min(ret, 1 + Best(mask & missedPoints[v[i]][v[j]]));
//        }
//    }
//
//    if (ret == INT_MAX) { ret = 1; }  // Silly Bug : What if nothing accessed that DP Logic
//    return memo[mask] = ret;
//}
//
//
//// If I, J on Same Line, What is the Mask if Missed Points
//void BuildRelations ()
//{
//    for (int i = 0; i < n; ++i) {
//        for (int j = 0; j < n; ++j) {
//            if (i != j) {
//                int tempMask = (1 << n) - 1;
//
//                tempMask = SetBit(tempMask, i, 0);
//                tempMask = SetBit(tempMask, j, 0);
//
//                for (int k = 0; k < n; ++k) {
//                    if (i != k && j != k) {
//                        int x1 = X[j] - X[i];
//                        int y1 = Y[j] - Y[i];
//                        int x2 = X[k] - X[i];
//                        int y2 = Y[k] - Y[i];
//
//                        if (x1 * y2 - y1 * x2 == 0)
//                            tempMask = SetBit(tempMask, k, 0);
//                    }
//                }
//
//                missedPoints[i][j] = tempMask;
//            }
//        }
//    }
//}
//
//int main ()
//{
//    int T;
//    cin >> T;
//
//    char *l = "";
//
//    for (int k = 1; k <= T; ++k) {
//        cout << l;
//        l = "\n";
//
//        cin >> n >> m;
//
//        for (int i = 0; i < n; ++i)
//            cin >> X[i] >> Y[i];
//
//        BuildRelations();
//
//        memset(memo, -1, sizeof(memo));
//
//        cout << "Case #" << k << ":\n";
//        cout << Best((1 << n) - 1) << endl;
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Pebbles -> DP With BitMasks --- ACM-ACPC-3995 ??

//#include <bits/stdc++.h>
//typedef long long ll;
//
//using namespace std;
//
//const int MAX = 15;
//ll memo[MAX][1 << MAX];
//vector<vector<int>> v(MAX, vector<int>(MAX));
//int n;
//
//typedef bitset<MAX> MASK;
//
//ll Best (int i, MASK mask)
//{
//    if (i == n) { return 0; }
//
//    ll &ret = memo[i][mask.to_ulong()];
//
//    if (ret != -1) { return ret; }
//
//    // Say N = 3, and parent is 010 ... then we allowed to try 2 1s inside 101 -> (101, 100, 001, 000)
//    mask.flip();
//    int maskCopy = mask.to_ulong() & ( (1 << n) - 1 );
//    mask.flip();    // Back Again ??
//
//    ret = 0;
//
//    for (int subMaskCopy = maskCopy; ; subMaskCopy = (subMaskCopy - 1) & maskCopy) {
//        MASK subMask = subMaskCopy;
//
//        bool ok = 1;
//        ll sum = 0;
//
//        for (int j = 0; j < n; ++j) {
//            if (j+1 < n && subMask[j+1] || (j-1 >= 0 && mask[j-1]) || (j+1 < n && mask[j+1])) {
//                ok = 0;
//                break;
//            }
//
//            sum += v[i][j];
//        }
//
//        if (ok)
//            ret = max(ret, sum + Best(i+1, subMask));
//
//        if (!subMaskCopy) { break; }
//    }
//
//    return ret;
//}
//
//int main ()
//{
//    while (!cin.eof()) {
//        string line;
//
//        v.clear();
//
//        while (!cin.eof() && getline(cin, line) && line != "") {
//            istringstream iss(line);
//            int k;
//
//            vector<int> cur;
//
//            while (iss >> k) {
//                cur.push_back(k);
//            }
//
//            v.push_back(cur);
//        }
//
//        n = v.size();
//
//        if (n == 0) { continue; }
//
//        memset(memo, -1, sizeof(memo));
//
//        ll ans = Best(0, 0);
//
//        cout << ans << endl;
//    }
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Expectation - Recursive Style ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//vector<vector<int>> child;
//
//double expectedSteps (int i)
//{
//    int n = child[i].size();
//
//    if (n == 0) { return 0; }
//
//    double prop = 1.0 / n;
//
//    double ret = 0;
//
//    for (int j = 0; j < n; ++j)
//        ret += prop * (1 + expectedSteps(child[i][j]));
//
//    return ret;
//}
//
//double expectedSteps2 (int i, int stepsSoFar)
//{
//    int n = child[i].size();
//
//    if (n == 0) { stepsSoFar; }
//
//    double prop = 1.0 / n;
//
//    double ret = 0;
//
//    for (int j = 0; j < n; ++j)
//        ret += prop * expectedSteps2(child[i][j], stepsSoFar + 1);
//
//    return ret;
//}
//
//int main ()
//{
//    child = vector<vector<int>> (12);
//
//    child[2].push_back(7);
//    child[2].push_back(5);
//    child[2].push_back(4);
//
//    child[5].push_back(9);
//    child[5].push_back(11);
//
//    child[9].push_back(4);
//
//    child[7].push_back(1);
//    child[7].push_back(6);
//
//    child[1].push_back(6);
//    child[1].push_back(3);
//
//    child[6].push_back(3);
//    child[6].push_back(11);
//
//    for (int i = 1; i < 12; ++i)
//        cout << i << " " << expectedSteps(i) << endl;
//
//    cout << "----------------------------------------\n";
//
//    for (int i = 1; i < 12; ++i)
//        cout << i << " " << expectedSteps2(i, 0w) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

#include <bits/stdc++.h>

using namespace std;

/*
 * Exact & atmost relationship
 *
 * E.g. Exact could be, How many ways to pick k balls out of n balls. Then Exact(K) = N choose K
 * 		Atmost could be, How many ways to pick maximum k balls out of n balls. Then Atmost(K) = SUM Exact(i) where i = [0-k]
 *
 * 	Why important? Cause we could get one from another. Sometimes doing exact is easier/more efficint...some times reverse is true.
 *
 * 	Exact(k) = Atmost(k) - Atmost(k-1)
 * 	Atmost(k) = SUM Exact(i) where i = [0-k]
 *
 * 	SUM Exact(i) where i = [start-end] =  Atmost(end) - Atmost(start-1)
 *
 * 	Notice how having atmost could answer us exact, and range sums in O(1)!
*/

//int n, rem;
//vector<int> mn, mx;
//int mem[1000][1000];
//
//int Exact (int i, int rem)
//{
//    if (rem < 0) { return 0; }
//
//    if (i = n) { return rem == 0; }
//
//    int ret = Exact(i, rem - 1) + Exact(i + 1, rem);
//
//    return ret;
//}
//
//int AtMost (int i, int rem)
//{
//    if (rem < 0) { return 0; }
//
//    if (i == n) { return 1; }
//
//    int ret = AtMost(i, rem - 1) + AtMost(i + 1, rem);
//
//    return ret;
//}
//
//int ExactStdeuntRange(int i, int rem)
//{
//	if(i == n)
//		return rem == 0;
//
//	int ret = 0;
//	for (int v = mn[i]; v < min(rem, mx[i]) + 1; ++v)
//		ret += ExactStdeuntRange(i + 1, rem - v);
//
//	return ret;
//}
//
//int AtMostStdeuntRange(int i, int rem)
//{
//	if (rem < 0) { return 0; }
//
//	if(i == n) { return 1; }
//
//	int ret = AtMostStdeuntRange(i, rem - 1) + AtMostStdeuntRange(i + 1, rem - mn[i]) - AtMostStdeuntRange(i + 1, rem - mx[i] -1);
//
//	return ret;
//}
//
//int ExactStdeuntRangeDP1 (int money)
//{
//	memset(mem, 0, sizeof mem);
//
//	mem[0][0] = 1;
//
//	for(int i = 1 ; i <= n; i++)
//		for(int j = mn[i-1] ; j <= money; j++)
//			 analyze your optimal substructure for a systematic behavior or any thing minimize order
//			for(int k = mn[i-1]; k <= min(mx[i-1], j); k++)
//                mem[i][j] += mem[i - 1][j - k];
//
//	return mem[n][money];
//}
//
//int ExactStdeuntRangeDP2 (int money)
//{
//	memset(mem, 0, sizeof mem);
//
//	mem[0][0] = 1;
//
//	for(int i = 1; i <= n; i++) {
//		for(int j = 1; j <= money; j++)	// cache table preprocessing
//			mem[i-1][j] += mem[i-1][j-1];
//
//		for(int j = mn[i-1]; j <= money; j++) {
//			int p = j - min(mx[i-1], j) -1;
//
//			mem[i][j] = mem[i-1][ j - mn[i-1] ] - (p == -1 ? 0 : mem[i-1][p]);
//		}
//	}
//
//	return mem[n][money];
//}
//
//int d1, d2;
//int cntWays(int i, int x, int y)	// cache table manipulation trick: From O(n^5) -> O(n^3)
//{
//	 some base case
//
//	int ret = 0;
//
//	for(int x1 = x - d1; x1 <= x + d1; ++x1)
//		for(int y1 = y - d2; y1 <= y + d2; ++y1)
//			ret += cntWays(i + 1, x1, y1);
//
//	return ret;
//}
//
//int main ()
//{
//    cin >> n >> rem;
//
//    mn = vector<int>(n);
//    mx = vector<int>(n);
//
//    for (int i = 0; i < n; ++i)
//        cin >> mn[i] >> mx[i];
//
//    cout << Exact(0, rem) << endl;
//    cout << AtMost(0, rem) << endl;
//    cout << ExactStdeuntRange(0, rem) << endl;
//	cout << AtMostStdeuntRange(0, rem) - AtMostStdeuntRange(0, rem-1) << endl;
//	cout << ExactStdeuntRangeDP1(rem) << endl;
//	cout << ExactStdeuntRangeDP2(rem) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// EggsDrop Problem From Floors ??

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAX_F = 201;
//const int MAX_G = 21;
//
//int mem[MAX_F][MAX_G];
//
//int eggDrop (int floor, int eggs)
//{
//    if (eggs == 1 || floor == 1 || floor == 0) { return floor; }
//
//    if (eggs == 0) { return INT_MAX; }
//
//    int &ret = mem[floor][eggs];
//
//    if (ret != -1) { return ret; }
//
//    ret = INT_MAX;
//
//    for (int f = 1; f <= floor; f++) {
//        int trail = 1 + max(eggDrop(f - 1, eggs - 1), eggDrop(floor - f, eggs));
//        ret = min(ret, trail);
//    }
//
//    return ret;
//}
//
//
//int main ()
//{
//    memset(mem, -1, sizeof mem);
//
//    int floors, eggs;
//    cin >> floors >> eggs;
//
//    cout << eggDrop(floors, eggs) << endl;
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//// Topcoder -> 12477 - PolygonTraversal

//#include <bits/stdc++.h>
//
//typedef bitset<18> MASK;
//
//using namespace std;
//
//int N;
//vector<int> points;
//ll mem[18][1 << 18];
//MASK origMask;
//
//bool possible (int st, int en, vector<int>& p)
//{
//    if (st > en) { swap(st, en); }
//
//    int inRange = 0, outRange = 0;
//
//    for (int i = 0; i < p; ++i) {
//        if (st < p[i] != st && p[i] != en) {
//            if (st < p[i] && p[i] < en)
//                inRange = 1;
//            else
//                outRange = 1;
//
//            if (inRange && outRange) { return 1; }
//        }
//    }
//
//    return 0;
//}
//
//
//int main ()
//{
//
//
//    return 0;
//}
//
//ll cnt (int i, MASK mask)
//{
//    ll &ret = mem[i][mask.to_ulong()];
//
//    if (ret != -1) { return ret; }
//
//    ret = 0;
//
//    vector<int> vis, notVis;
//
//    for (int j = 0; j < N; ++j) {
//        if (!mask[j])
//            notVis.push_back(j);
//        else
//            vis.push_back(j);
//    }
//
//    if (mask == (1 << N) - 1)
//        return ret = possible(i, points[0], vis);
//
//    for (int i = 0; i < notVis; ++i) {
//        if (possible(i, notVis[j], vis)) {
//            MASK maskcpy = mask;
//            maskcpy[notVis[j]] = 1;
//            ret += cnt(notVis[j], maskcpy);
//        }
//    }
//
//    return ret;
//}

// -------------------------------------------------------------------------------------------------------------

// Cyclic Recurrence - Indirect Cycle ??

#include <bits/stdc++.h>

using namespace std;

int adj[1][1];
int n;

int ShortestPath (int i, int j)
{
    int mn = adj[i][j];

    for (int k = 0; k < n; ++k)
        if (k != i && k != j)
            mn = min(mn, ShortestPath(i, k) + ShortestPath(k, j));

    return mn;
}

int Floyd (int i, int j, int k)
{
    if (k == 0)
        return adj[i][j];

    return min(Floyd(i, j, k-1), Floyd(i, k, k-1) + Floyd(k, j, k-1));
}


/*
Let say we have a tree( N = 1600 node, each child has up to 4 children). We have a goal node, and
at each step we pick a neighbor to move to (even if visited before and even backing to may parent)

We want to calculate expected number of steps of each node to reach goal node.

A simple code that do it is
double exp(int cur)
{
   if(cur == target) return 0;
   for each child
       ret += (1/children) * exp(next child)

   return 1 + ret;
}

It is clear that calling a node will call me back sooner or later. And we can not mark visited nodes as it violates required.

Let's give each state a variable name. E.g. A0 means first node, A1 2nd....

Let's mathematically formulate the above call

	Say in exp(cur) cur is 3. And it will call 3 children, 4, 5, 8. Let p = 1/3, probability of choice

	Then A3 = 1 + p*A4 + p*A5 + p * A8
		Reformulate: A3 - p*A4 - p*A5 - p * A8 = 1

	Do so for each possible state. Now you have N variables and N equations. Run


What about mathematical equations.
let say we have cs=3 children
A = ( (C[0]+1) + (C[1]+1) + (C[2]+1) ) / cs = 1 + C[0]/cs+C[1]/cs+C[2]/cs
Reformulate:
C[0]/cs + C[1]/cs + C[2]/cs - A = 1

And so on for each node

For starting node A[goal] = 0

Run Gaussian elimination and get answer of any state. Note, matrix is sparse, so probably will be O(n^2) not O(n^3) for smart implementation.

Finally, when Equation is of 2/3 variables only, it may be solved linearly in adhock way. If matrix is Tridiagonal, an O(N) standrad algorithm exist.


*/


int main ()
{
    return 0;
}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------

//#include <bits/stdc++.h>
//
//using namespace std;
//
//
//
//int main ()
//{
//
//
//    return 0;
//}

// -------------------------------------------------------------------------------------------------------------
