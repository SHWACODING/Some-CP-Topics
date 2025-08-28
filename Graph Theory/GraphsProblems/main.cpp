//// ******************* Some Graph Problems From Different Sources *******************
//// ----------------------------------------------------------------------------------

//// https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=1393

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;

//// Recursive Solution ??

// int dx[] = { -1, 0, 0 };
// int dy[] = { 0, 1, -1 };
// string dir[] = { "forth", "right", "left" };
//
// string path = "IEHOVA#"; // Only One Solution -> The Path I Would Walk Through ??
//
// int n, m;
// char road[9][9];
//
// bool Valid(int i, int j) { return i >= 0 && i < n && j >= 0 && j < m; }
//
// vector<string> res;
//
// void dfs_path (int i, int j, int idx) {
//     if (idx > path.size()) return;
//
//     for (int k = 0; k < 3; ++k) {
//         int toX = i + dx[k];
//         int toY = j + dy[k];
//
//         if (Valid(toX, toY) && road[toX][toY] == path[idx]) {
//             res.push_back(dir[k]);
//             dfs_path(toX, toY, idx + 1);
//         }
//     }
// }
//
// int main ()
// {
//     int T;
//     cin >> T;
//
//     while (T--) {
//         cin >> n >> m;
//
//         pair<int, int> start;
//
//         for (int i = 0; i < n; ++i) {
//             for (int j = 0; j < m; ++j) {
//                 cin >> road[i][j];
//
//                 if (road[i][j] == '@')
//                     start = { i, j };
//             }
//         }
//
//         res.clear();
//
//         dfs_path(start.first, start.second, 0);
//
//         cout << res[0];
//
//         for (int i = 1; i < res.size(); ++i)
//             cout << " " << res[i];
//         cout << endl;
//
//     }
//
//     return 0;
// }

//// Iterative Solution ??

// int dx[] = { -1, 0, 0 };
// int dy[] = { 0, 1, -1 };
// string dir[] = { "forth", "right", "left" };
//
// string path = "IEHOVA#"; // Only One Solution -> The Path I Would Walk Through ??
//
// int n, m;
// char road[9][9];
//
// bool Valid(int i, int j) { return i >= 0 && i < n && j >= 0 && j < m; }
//
// int main ()
// {
//     int T;
//     cin >> T;
//
//     while (T--) {
//         cin >> n >> m;
//
//         pair<int, int> start, end;
//
//         for (int i = 0; i < n; ++i) {
//             for (int j = 0; j < m; ++j) {
//                 cin >> road[i][j];
//
//                 if (road[i][j] == '@')
//                     start = {i, j};
//                 else if (road[i][j] == '#')
//                     end = {i, j};
//             }
//         }
//
//         vector<string> res;
//         int idx = 0;
//
//         while (start != end) {
//             for (int i = 0; i < 3; ++i) {
//                 int toX = start.first + dx[i];
//                 int toY = start.second + dy[i];
//
//                 if (Valid(toX, toY) && road[toX][toY] == path[idx]) {
//                     start = { toX, toY };
//                     res.push_back(dir[i]);
//                     idx++;
//                     break;
//                 }
//             }
//         }
//
//         cout << res[0];
//         for (int i = 1; i < res.size(); ++i)
//             cout << " " << res[i];
//         cout << endl;
//     }
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

//// https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=288

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int dx[8] = { 0, 0, 1, -1, 1, -1, 1, -1 };
// int dy[8] = { 1, -1, 0, 0, 1, -1, -1, 1 };
//
// int n;
// char grid[30][30];
// bool seen[30][30];
//
// bool Valid (int i, int j) { return i >= 0 && i < n && j >= 0 && j < n; }
//
// void dfs (int i, int j) {
//     if (seen[i][j]) return;
//
//     seen[i][j] = true;
//
//     for (int k = 0; k < 8; ++k) {
//         int xc = i + dx[k];
//         int yc = j + dy[k];
//
//         if (Valid(xc, yc) && !seen[xc][yc] && grid[xc][yc] == '1')
//             dfs(xc, yc);
//     }
// }
//
// int main ()
// {
//     int tc = 1;
//
//     while (cin >> n) {
//         for (int i = 0; i < n; ++i)
//             cin >> grid[i];
//
//         memset(seen, false, sizeof(seen));
//
//         int ans = 0;
//
//         for (int i = 0; i < n; ++i) {
//             for (int j = 0; j < n; ++j) {
//                 if (!seen[i][j] && grid[i][j] == '1') {
//                     dfs(i, j);
//                     ++ans;
//                 }
//             }
//         }
//
//         cout << "Image number " << tc++ << " contains " << ans << " war eagles." << endl;
//     }
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

//// https://onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=136

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// const int ALPHABET = 26;
//
// vector<int> adjList[ALPHABET];
// bool visited[ALPHABET] {false};
// bool used[ALPHABET] {false};
// stack<int> topological_sort;
//
// void build_graph (const string& a, const string& b) {
//     int len = min(a.size(), b.size());
//
//     for (int i = 0; i < len; i++) {
//         if (a[i] != b[i]) {
//             int u = a[i] - 'A';
//             int v = b[i] - 'A';
//
//             adjList[u].push_back(v);
//
//             break;
//         }
//     }
// }
//
// void dfs (int node) {
//     visited[node] = true;
//
//     for (auto neighbor: adjList[node])
//         if (!visited[neighbor])
//             dfs(neighbor);
//
//     topological_sort.push(node);
// }
//
// int main ()
// {
//     vector<string> words;
//     string s;
//
//     // Read Words ??
//     while (cin >> s && s != "#") {
//         words.push_back(s);
//
//         for (char c: s)
//             used[c - 'A'] = true;
//     }
//
//     // Build Graph ??
//     for (size_t i = 0; i + 1 < words.size(); i++)
//         build_graph(words[i], words[i + 1]);
//
//     // DFS On All Used and Not Visited Nodes in the Graph ??
//     for (int i  =0; i < ALPHABET; ++i)
//         if (used[i] && !visited[i])
//             dfs(i);
//
//     // Print Topological Sorted Stack ??
//     while (!topological_sort.empty()) {
//         cout << (char)(topological_sort.top() + 'A');
//         topological_sort.pop();
//     }
//     cout << endl;
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

//// https://www.spoj.com/problems/TOE1/

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// bool Is_Win (string config) {
//     bool rows =
//         (config[0] != '.' && config[0] == config[1] && config[1] == config[2]) ||
//         (config[3] != '.' && config[3] == config[4] && config[4] == config[5]) ||
//         (config[6] != '.' && config[6] == config[7] && config[7] == config[8]);
//
//     bool columns =
//         (config[0] != '.' && config[0] == config[3] && config[3] == config[6]) ||
//         (config[1] != '.' && config[1] == config[4] && config[4] == config[7]) ||
//         (config[2] != '.' && config[2] == config[5] && config[5] == config[8]);
//
//     bool diagonals =
//         (config[0] != '.' && config[0] == config[4] && config[4] == config[8]) ||
//         (config[2] != '.' && config[2] == config[4] && config[4] == config[6]);
//
//     return rows || columns || diagonals;
// }
//
// int main ()
// {
//     int T;
//     cin >> T;
//
//     while (T--) {
//         string board = "";
//
//         for (int i = 0; i < 3; ++i) {
//             string row;
//             cin >> row;
//
//             board += row;
//         }
//
//         string start = ".........";
//
//         queue<pair<string, bool>> qu;
//         qu.push(make_pair(start, true));
//
//         string ans = "no";
//
//         while (!qu.empty()) {
//             string cur = qu.front().first;
//             bool cur_player = qu.front().second;
//             qu.pop();
//
//             if (cur == board) {
//                 ans = "yes";
//                 break;
//             }
//
//             if (Is_Win(cur)) { continue; }
//
//             for (int i = 0; i < 9; ++i) {
//                 if (cur[i] == '.') {
//                     cur[i] = (cur_player ? 'X' : 'O');
//
//                     if (cur[i] == board[i])
//                         qu.push(make_pair(cur, 1 ^ cur_player));
//
//                     cur[i] = '.';
//                 }
//             }
//         }
//
//         cout << ans << endl;
//     }
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

//// https://www.spoj.com/problems/TOE2/

#include<bits/stdc++.h>
#define ll long long;

using namespace std;

bool Is_Win (string config) {
    bool is_full = true;
    for (int i = 0; i < config.size(); i++) {
        if (config[i] == '.') {
            is_full = false;
            break;
        }
    }

    bool rows =
        (config[0] != '.' && config[0] == config[1] && config[1] == config[2]) ||
        (config[3] != '.' && config[3] == config[4] && config[4] == config[5]) ||
        (config[6] != '.' && config[6] == config[7] && config[7] == config[8]);

    bool columns =
        (config[0] != '.' && config[0] == config[3] && config[3] == config[6]) ||
        (config[1] != '.' && config[1] == config[4] && config[4] == config[7]) ||
        (config[2] != '.' && config[2] == config[5] && config[5] == config[8]);

    bool diagonals =
        (config[0] != '.' && config[0] == config[4] && config[4] == config[8]) ||
        (config[2] != '.' && config[2] == config[4] && config[4] == config[6]);

    return is_full || rows || columns || diagonals;
}

void Construct_Graph (set<string>& valid) {
    string state = ".........";
    queue<string> state_q;
    queue<int> turn_q;
    char turn[] = "XO";

    state_q.push(state);
    turn_q.push(0);
    valid.insert(state);

    while (!state_q.empty()) {
        string c_state = state_q.front();
        int c_turn = turn_q.front();

        state_q.pop();
        turn_q.pop();

        if (Is_Win(c_state)) { continue; }

        for (int i = 0; i < 9; ++i) {
            if (c_state[i] == '.') {
                string n_state = c_state;
                n_state[i] = turn[c_turn];

                if (valid.find(n_state) == valid.end()) {
                    valid.insert(n_state);
                    state_q.push(n_state);
                    turn_q.push(1 - c_turn);
                }
            }
        }
    }
}

int main ()
{
    set<string> valid;
    Construct_Graph(valid);

    char str[10];
    string state;
    while (true) {
        cin >> str;
        state = str;

        if (state == "end") { break; }

        if (valid.find(state) != valid.end() && Is_Win(state))
            cout << "valid\n";
        else
            cout << "invalid\n";
    }

    return 0;
}

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------

// #include<bits/stdc++.h>
// #define ll long long;
//
// using namespace std;
//
// int main ()
// {
//
//
//     return 0;
// }

// ------------------------------------------------------------------------------------------------------
