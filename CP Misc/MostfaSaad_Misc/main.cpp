#include <bits/stdc++.h>
#define ll long long

const int MAXN = 1e5 + 5;
const int MAXA = 1e6 + 5;
const int BLOCK_SIZE = 320; // ~sqrt(MAXN)

int n, q;
int arr[MAXN];
int freq[MAXA];
int answer[MAXN];
int current_answer = 0;

using namespace std;

//// Prefix Sum == Cumulative Sum ---- Recursively ??

int sum_range_1 (int S, int E, vector<int> & prefix_sum)
{
    if (S == 0) { return prefix_sum[E]; }

    // Sum From    End   To       Start - 1
    return prefix_sum[E] - prefix_sum[S - 1];
}

int sum_range_2 (int S, int E, vector<int> & cumulative_sum)
{
    return cumulative_sum[E] - cumulative_sum[S - 1];
}

// Sum ((i, j) (k, l)) Where (k, l) Is The Bottom Right Or The Needed 2D-Place To Sum From (0, 0) To it
int sum_range_2d (int i, int j, int k, int l, vector<vector<int>> & S)
{
    // Image it as The Coordinates of Rectangle ??
    return S[k][l] - S[k][j - 1] - S[i - 1][l] + S[i - 1][j - 1];
}

void Zero_Based_Range_Sum ()
{
    vector<int> A { 2, 1, 4, 5, 3, 7 };
    vector<int> S(A.size(), 0);

    // Pre-Processing Compute Cumulative Sum On Array S ??
    for (int i = 0; i < (int) A.size(); ++i)
        S[i] += (i == 0) ? A[i] : A[i] + S[i - 1];

    // Now The Content of The Array S is The Cumulative Sum ??

    cout << sum_range_1(0, 5, S) << endl;
    cout << sum_range_1(1, 5, S) << endl;
    cout << sum_range_1(2, 4, S) << endl;
}

void One_Based_Range_Sum ()
{
    vector<int> A { 0, 2, 1, 4, 5, 3, 7 };
    vector<int> S(A.size(), 0);

    for (int i = 0; i < (int) A.size(); ++i)
        S[i] += A[i] + S[i - 1];

    cout << sum_range_2(1, 6, S) << endl;
    cout << sum_range_2(2, 6, S) << endl;
    cout << sum_range_2(3, 5, S) << endl;
}

void Accumulate_Sum_2D ()
{
    // 1-Based Matrix => Append Extra Top Row and Col With Zero ??

    vector<vector<int>> A {
        { 0, 0, 0, 0, 0, 0 },
        { 0, 1, 2, 2, 4, 1 },
        { 0, 3, 4, 1, 5, 2 },
        { 0, 2, 3, 3, 2, 4 },
        { 0, 4, 1, 5, 4, 6 },
        { 0, 6, 3, 2, 1, 3 },
    };

    // Accumulate Each Row ??
    for (int i = 1; i < (int) A.size(); ++i)
        for (int j = 1; j < (int) A[0].size(); ++j)
            A[i][j] += A[i][j - 1];

    // Accumulate Each Column ??
    for (int i = 1; i < (int) A.size(); ++i)
        for (int j = 1; j < (int) A[0].size(); ++j)
            A[i][j] += A[i - 1][j];

    // 1, 5, 2
    // 3, 2, 4
    cout << sum_range_2d (2, 3, 3, 5, A);
}

// -------------------------------

// Codeforces Problem => https://codeforces.com/contest/433/problem/B ??

ll Range_Sum (int L, int R, vector<ll> & prefix_sum)
{
    return prefix_sum[R] - prefix_sum[L - 1];
}

// -------------------------------------------------------------------------------------------------

// Two Pointers Technique ??

// Fixed Size Sliding Window Using 2 Pointers ????
bool FindSumOfTwoNumbersSorted (vector<int> & A, ll sum)
{
    sort(A.begin(), A.end());

    int L = 0, R = A.size() - 1;

    while (L < R) {
        if (A[L] + A[R] == sum) {
//            cout << A[L] << " + " << A[R] << " = " << sum << endl;
            return 1;
        }
        else if (A[L] + A[R] > sum) { R--; }
        else { L++; }
    }


    return 0;
}

// Variable Size Sliding window Using 2 Pointers ????

bool FindSumOfTwoNumbersNotSorted (vector<int> & A, ll M)
{
    int L = 0, R = 0;
    ll sum = 0, ans = 0;

    int n = A.size();

    while (L < n) {
        while (R < n && sum + A[R] <= M) {
            sum += A[R];
            R++;
        }

        ans = max(ans, sum);
        sum -= A[L];
        L++;
    }

//    cout << ans << endl;

    if (ans == M) { return 1; }
    else { return 0; }
}

bool FindSlidingWindowWithMaxKDistinct (vector<int> & A, int K)
{
    int L = 0, R = 0, ans = INT_MAX;
    map<int, int> cnt;
    set<int> S;

    int n = A.size();

    while (L < n) {
        while (R < n && S.size() < K) {
            S.insert(A[R]);
            cnt[A[R]]++;
            R++;
        }

        if (S.size() >= K)
            ans = min(ans, R - L);

        if (cnt[A[L]] == 1)
            S.erase(A[L]);

        cnt[A[L]]--;
        L++;
    }

    if (S.empty())
        return 1;
    else
        return 0;
}

// -------------------------------------------------------------------------------------------------

//// MO's Algorithm ??

// Befoooooore MO's Algorithm => Only Usual Brute Force Algorithm ??

int HowManyElementsRepeated3Times (vector<int> & A, int L, int R)
{
    map<int, int> Freq;
    int ans = 0;

    for (int i = L; i <= R; ++i) {
        Freq[A[i]]++;

        if (Freq[A[i]] == 3) { ans++; }
    }

    return ans;
}

// An Optimization of that Brute Force ??

void Add(vector<int> &A, int pos, map<int, int> &Freq, int &ans) {
    Freq[A[pos]]++;

    if (Freq[A[pos]] == 3)
        ans++;
}

void Remove(vector<int> &A, int pos, map<int, int> &Freq, int &ans) {
    if (Freq[A[pos]] == 3)
        ans--;

    Freq[A[pos]]--;
}

int HowManyElementsRepeated3TimesEfficient(vector<int> &A, int L, int R) {
    int currentL = 0, currentR = -1, ans = 0;

    map<int, int> Freq;

    while (currentR < R) {
        currentR++;
        Add(A, currentR, Freq, ans);
    }

    while (currentL < L) {
        Remove(A, currentL, Freq, ans);
        currentL++;
    }

    while (currentL > L) {
        currentL--;
        Add(A, currentL, Freq, ans);
    }

    while (currentR > R) {
        Remove(A, currentR, Freq, ans);
        currentR--;
    }

    return ans;
}

// Implement MO's Algorithm ??

struct Query {
    int l, r, idx;

    bool operator<(const Query& other) const {
        int block_a = l / BLOCK_SIZE;
        int block_b = other.l / BLOCK_SIZE;
        if (block_a != block_b) return block_a < block_b;
        return (block_a & 1) ? (r > other.r) : (r < other.r); // zigzag for better performance
    }
};

void Add(int index) {
    freq[arr[index]]++;
    if (freq[arr[index]] == 1) current_answer++;
}

void Remove(int index) {
    freq[arr[index]]--;
    if (freq[arr[index]] == 0) current_answer--;
}

// -------------------------------------------------------------------------------------------------

// Coordinate Compression ??

vector<int> coordinate_compression (vector<int> x, int start = 0, int step = 1) {
    set<int> unique(x.begin(), x.end());
    map<int, int> valPosMap;

    int idx = 0;
    for (auto val: unique) {
        valPosMap[val] = start + idx * step;
        ++idx;
    }

    for (auto &x_pos: x)
        x_pos = valPosMap[x_pos];

    return x;
}

void coordinate_compress (vector<int> &axis, vector<int> &iToV, map<int, int> &vToI, int start = 0, int step = 1) {
    for (auto &x_pos: axis)
        vToI[x_pos] = 0;

    int n = vToI.size();
    iToV.resize(start + step * n);

    int idx = 0;

    for (auto &entry: vToI) {
        entry.second = start + step * idx;
        iToV[entry.second] = entry.first;
        ++idx;
    }

    for (auto &x_pos: axis)
        x_pos = vToI[x_pos];
}

// -------------------------------------------------------------------------------------------------




// -------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

//// Prefix ( Cumulative ) Sum ??

//    Zero_Based_Range_Sum();
//
//    cout << endl;
//
//    One_Based_Range_Sum();
//
//    cout << endl;
//
//    Accumulate_Sum_2D();

// ---------------------------------------------------------------------------------------------

//// https://codeforces.com/contest/433/problem/B

//    int n;
//    cin >> n;
//
//    vector<int> vec(n);
//
//    for (int i = 0; i < n; ++i)
//        cin >> vec[i];
//
//    vector<ll> prefix_sum(n + 1, 0);
//
//    for (int i = 1; i <= n; ++i)
//        prefix_sum[i] = vec[i - 1] + prefix_sum[i - 1];
//
//    vector<int> vec_sorted = vec;
//    sort(vec_sorted.begin(), vec_sorted.end());
//
//    vector<ll> prefix_sum_sorted (n + 1, 0);
//
//    for (int i = 1; i <= n; ++i)
//        prefix_sum_sorted[i] = vec_sorted[i - 1] + prefix_sum_sorted[i - 1];
//
//    int m;
//    cin >> m;
//
//    while (m--) {
//        int type, L, R;
//        cin >> type >> L >> R;
//
//        if (type == 1)
//            cout << Range_Sum(L, R, prefix_sum) << endl;
//        else if (type == 2)
//            cout << Range_Sum(L, R, prefix_sum_sorted) << endl;
//    }

// ---------------------------------------------------------------------------------------------

//// Two Pointers Technique ??

//    // Fixed Size Sliding Window Using 2 Pointers ????
//    vector<int> A { 2, 4, 5, 7, 8, 20 };
//
//    cout << FindSumOfTwoNumbersSorted(A, 11) << endl;

//    // Variable Size Sliding window Using 2 Pointers ??
//    vector<int> A { 2, 4, 3, 9, 6, 3, 1, 5 };
//
//    cout << FindSumOfTwoNumbersNotSorted(A, 10) << endl;

//    vector<int> A { 1, 2, 3, 4, 5, 6, 7, 8 ,9 };
//
//    cout << FindSlidingWindowWithMaxKDistinct(A, 5) << endl;

// ---------------------------------------------------------------------------------------------

//// MO's Algorithm ??

//    // Before MO's Algorithm ??
//    vector<int> A { 1, 2, 3, 1, 1, 2, 1, 2, 3, 1 };
//
//    cout << HowManyElementsRepeated3Times(A, 0, 4) << endl;
//    cout << HowManyElementsRepeated3Times(A, 1, 8) << endl << endl;
//
//    cout << HowManyElementsRepeated3TimesEfficient(A, 0, 4) << endl;
//    cout << HowManyElementsRepeated3TimesEfficient(A, 1, 8) << endl;


//    // Implement MO's Algorithm ??
//
//    cin >> n >> q;
//
//    for (int i = 0; i < n; ++i)
//        cin >> arr[i];
//
//    vector<Query> queries(q);
//    for (int i = 0; i < q; ++i) {
//        int l, r;
//        cin >> l >> r;
//        --l; --r; // Convert to 0-based
//        queries[i] = {l, r, i};
//    }
//
//    sort(queries.begin(), queries.end());
//
//    int l = 0, r = -1;
//    for (auto &q : queries) {
//        while (l > q.l) Add(--l);
//        while (r < q.r) Add(++r);
//        while (l < q.l) Remove(l++);
//        while (r > q.r) Remove(r--);
//
//        answer[q.idx] = current_answer;
//    }
//
//    for (int i = 0; i < q; ++i)
//        cout << answer[i] << '\n';

// ---------------------------------------------------------------------------------------------

//// Coordinate Compression ??

    // vector<int> original { 100, 500, 100, 200, 300 };
    //
    // cout << "Original Vector => \n";
    // for (auto val: original)
    //     cout << val << " ";
    // cout << endl;
    //
    // vector<int> compressed = coordinate_compression(original);
    // // vector<int> compressed = coordinate_compression(original, 2, 2);
    //
    // cout << "Compressed Vector => \n";
    // for (auto val: compressed)
    //     cout << val << " ";
    // cout << endl;

// ---------------------------------------------------------------

//    vector<int> arr = {40, 10, 40, 30, 20};
//    vector<int> iToV;
//    map<int, int> vToI;
//
//    cout << "Original array:\n";
//    for (int val : arr)
//        cout << val << " ";
//    cout << "\n";
//
//    coordinate_compress(arr, iToV, vToI);
//    // coordinate_compress(arr, iToV, vToI , 2, 2);
//
//    cout << "Compressed array:\n";
//    for (int val : arr)
//        cout << val << " ";
//    cout << "\n";
//
//    cout << "Mapping from compressed to original (iToV):\n";
//    for (int i = 0; i < iToV.size(); ++i)
//        cout << i << ": " << iToV[i] << "\n";
//
//    cout << "Mapping from original to compressed (vToI):\n";
//    for (auto &entry : vToI)
//        cout << entry.first << ": " << entry.second << "\n";

// ---------------------------------------------------------------------------------------------

//// Convert a Grid of Chars into Grid of Numbers ??
//  ...S.           00010
//  ##E.#     ->    33203
//  ...#.           00030

//    vector<string> gridChar = {
//        "...S.",
//        "##E.#",
//        "...#."
//    };
//
//    map<char, int> toInt = {
//        {'.', 0},
//        {'S', 1},
//        {'E', 2},
//        {'#', 3}
//    };
//
//    map<int, char> toChar = {
//        {0, '.'},
//        {1, 'S'},
//        {2, 'E'},
//        {3, '#'}
//    };
//
//    int rows = gridChar.size();
//    int cols = gridChar[0].size();
//
//    vector<vector<int>> gridInt(rows, vector<int>(cols));
//
//    // Convert from char to int
//    for (int i = 0; i < rows; ++i)
//        for (int j = 0; j < cols; ++j)
//            gridInt[i][j] = toInt[gridChar[i][j]];
//
//    // Print the integer grid
//    cout << "Grid of integers:\n";
//    for (int i = 0; i < rows; ++i) {
//        for (int j = 0; j < cols; ++j) {
//            cout << gridInt[i][j];
//        }
//        cout << endl;
//    }
//
//    // Optional: Convert back to char grid
//    cout << "\nConverted back to char grid:\n";
//    for (int i = 0; i < rows; ++i) {
//        for (int j = 0; j < cols; ++j) {
//            cout << toChar[gridInt[i][j]];
//        }
//        cout << endl;
//    }

// ---------------------------------------------------------------------------------------------

//// Modules Expression ??

//    int a, b, c, x;
//    cin >> a >> b >> c >> x;
//
//    // 2 Numbers ?
//    cout << a % b << endl;
//    cout << a - b * floor(a / b) << endl;
//
//    cout << endl;
//
//    // Distributive Property ?
//    cout << (a + b + c) % x << endl;
//    cout << (a%x + b%x + c%x) % x << endl;

    // Neagtive MOD ?
    int neg, X;
    cin >> neg >> X;
                // Here It Completes a Full Cycle To Be Positive ?
    int posMOD = (neg % X + X) % X;

    cout << posMOD << endl;

// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

////



// ---------------------------------------------------------------------------------------------

    return 0;
}
