#include <bits/stdc++.h>

typedef long long ll;

using namespace std;

//////// ************ Graph Traversal ************

////// *** 1. Depth First Search - DFS ***

const int MAX = 100;

int nodes, edges;
vector<vector<int>> adjList;
vector<bool> visited;
vector<int> topologicalSort;

//         Start Node
void DFS (int node)
{
    visited[node] = true;

    for (auto neighbor: adjList[node])
        if (!visited[neighbor])
            DFS(neighbor);

    // Till Here We Finished DFS ????

    // Push After Visiting All Children Into topologicalSort vec ??
    topologicalSort.push_back(node);
}

// Count Connected Components in the Graph ??

int countConnectedComponents ()
{
    int cnt = 0;
    visited.assign(nodes, false);

    for (int i = 0; i < nodes; ++i) {
        if (!visited[i]) {
            DFS(i);
            cnt++;
        }
    }

    return cnt;
}

// DFS for edge classification (to detect cycles)

vector<int> startTime, finishTime; // For Edge Classification ??
bool hasCycle = false;
int timer = 0;

void DFS_edgeClassification (int node)
{
    startTime[node] = timer++;

    for (auto neighbor: adjList[node]) {
        if (startTime[neighbor] == -1) // Not visited Before. Treed Edge
            DFS_edgeClassification(neighbor);
        else {
            if (finishTime[neighbor] == -1) // then this is ancestor that called us and waiting us to finish. Then Cycle. Back Edge
                hasCycle = 1;
            else if (startTime[node] < startTime[neighbor]) // then you are my descendant
                ;  // Forward Edge
            else
                ;  // Cross Edge
        }
    }

    finishTime[node] = timer++;
}

// Flood Fill...given maze where cells are . or X You start at (0, 0) how many cells you could reach?
/*

..X.
.X.X
..X.

...X.
..X..
.X...
X....


....X...
....XXXX
..X.....
.X....XX
..X.X.X.
..X...X.
...X..XX

*/

const int MAXN = 100;
char maze[MAXN][MAXN];
bool vis[MAXN][MAXN];
int nRows, nCols;
int cnt = 0;

// Helper: Check if position is valid
bool Valid (int r, int c)
{
    return r >= 0 && r < nRows && c >= 0 && c < nCols;
}

void DFS_FloodFill_CntReachableCells (int r, int c)
{
    if (!Valid(r, c) || maze[r][c] == 'X' || vis[r][c])
        return; // invalid position or block position

    vis[r][c] = true; // we just visited it, don't allow any one back to it
    cnt++; // count the reachable cell

    // Explore the 4 neighbor cells
    DFS_FloodFill_CntReachableCells(r - 1, c); // Up
    DFS_FloodFill_CntReachableCells(r + 1, c); // Down
    DFS_FloodFill_CntReachableCells(r, c - 1); // Left
    DFS_FloodFill_CntReachableCells(r, c + 1); // Right
}


// ----------------------------------------------------------------------------------------------------

////// *** 2. Breadth First Search - BFS ***

const int INF = INT_MAX;

// ==========================
// BFS #1 - Classic Version
// ==========================
// Returns a vector containing the shortest distance from source node `source` to all nodes

vector<int> BFS (int source, vector<vector<int>>& adjList)
{
    vector<int> distance(adjList.size(), INF);
    queue<pair<int, int>> q;                             // Pair stores (node, depth/level)

    q.push(make_pair(source, 0));                        // Push source node with depth 0
    distance[source] = 0;                                // distance to itself is zero

    while(!q.empty()) {
        int cur = q.front().first;                       // Get the front node from the queue
        int depth = q.front().second;                    // Get the node depth
        q.pop();                                         // Remove that node now from the queue

        for (int i = 0; i < adjList[cur].size(); ++i) {
            int neighbor = adjList[cur][i];              // Get each neighbor to our node

            if (distance[neighbor] == INF) {             // If neighbor hasn't been visited => Still INF
                distance[neighbor] = depth + 1;          // Set its distance (depth + 1)
                q.push(make_pair(neighbor, depth + 1));  // Add that node to queue with updated depth
            }
        }
    }

    // Return distances from source to each node
    return distance; // cur is the furthest node from source with depth (depth)
}

// ==========================
// BFS #2 - Level-Order Style
// ==========================
// Similar to BFS1 but processes level-by-level using size of queue

vector<int> BFS2 (int source, vector<vector<int>>& adjList)
{
    vector<int> distance(adjList.size(), INF);
    queue<int> q;

    q.push(source);                                      // Start from source node
    distance[source] = 0;                                // distance to itself is zero

    int depth = 0;                                       // at Start Depth is zero, No Elements

    while (!q.empty()) {
        int levelSize = q.size();                        // Number of nodes in the current level

        while (levelSize--) {
            int cur = q.front();                         // Get cur Node
            q.pop();                                     // Remove That node from queue

            for (int i = 0; i < adjList[cur].size(); ++i) {
                int neighbor = adjList[cur][i];          // Get each neighbor

                if (distance[neighbor] == INF) {         // If Not Visited
                    distance[neighbor] = depth + 1;      // Set Its Distance
                    q.push(neighbor);                    // Add that neighbor to queue
                }
            }
        }

        depth++;      // Move to next level after finishing current
    }

    // Return distances from source to each node
    return distance; // cur is the furthest node from source with depth (depth)
}

// ============================================
// BFS PATH - Finds Shortest Path from s to d
// ============================================

vector<int> BFSPath (int s, int d, vector<vector<int>>& adjList)
{
    int n = adjList.size();
    vector<int> distance (n, INF);
    vector<int> parent(n, -1);                                  // To reconstruct path later
    queue<int> q;                                               // Queue for BFS

    q.push(s);                                                  // Start from s
    distance[s] = 0;                                            // distance to itself is 0

    bool found = false;

    while (!q.empty() && !found) {
        int levelSize = q.size();                               // Nodes at current level

        while (levelSize-- && !found) {
            int cur = q.front();                                // Get current node
            q.pop();                                            // Remove that node now from queue

            for (int i = 0; i < adjList[cur].size(); ++i) {
                int neighbor = adjList[cur][i];                 // Get neighbor of cur

                if (distance[neighbor] == INF) {                // If neighbor Not Visited
                    distance[neighbor] = distance[cur] + 1;     // Update the distance of neighbor
                    parent[neighbor] = cur;                     // Store parent to reconstruct path
                    q.push(neighbor);                           // Add that neighbor to queue

                    if (neighbor == d) {                        // If we reached destination
                        found = true;                           // Stop the search
                        break;
                    }
                }
            }
        }
    }

    // Reconstruct the path from d to s using parent[] ??
    vector<int> path;

    while (d != -1) {                               // Since d != 1 => means it reaches its distination
        path.push_back(d);                          // Add it path vector
        d = parent[d];                              // Update d Now With each ele in parent that store the rael path
    }

    // Now we have the path from d to s

    reverse(path.begin(), path.end());                  // Reverse to get path from s to d

    return path;
}

// ----------------------------------------------------------------------------------------------------

//// Tree Diameter ??

// The diameter of a tree is the length of the longest path between any two nodes in the tree.
// There are some nodes that must be part of the diameter
// Diameter either pass with me (sum of 2 highest sub-trees) or don't, then diameter pass with a children
// return pair(diameter, height)
//// This Algorithm Does not work for Grappphs ?????

pair<int, int> treeDiameter (int node, int parent, vector<vector<int>>& adjList)
{
    int maxDiameter = 0;

    // Array to track the top 2 child heights (we use 3 to simplify sorting)
    int topHeights[3] { -1, -1, -1 };

    // Traverse all children
    for (int i = 0; i < adjList[node].size(); ++i) {
        int child = adjList[node][i];

        if (child == parent) { continue; }  // Skip the parent to avoid cycles

        // Recursively get the diameter and height from child
        pair<int, int> childResult = treeDiameter(child, node, adjList);

        int childDiameter = childResult.first;
        int childHeight = childResult.second;

        // Update max diameter found so far
        maxDiameter = max(maxDiameter, childDiameter);

        // Add child height + 1 (for the edge to this child) to the array
        topHeights[0] = childHeight + 1; // if It Weighted -> Instead of adding 1 add that weight ??

        // Sort to keep top two heights in topHeights[1] and topHeights[2]
        sort(topHeights, topHeights + 3);
    }

    // Replace uninitialized heights with 0
    for (int i = 0; i < 3; ++i)
        if (topHeights[i] == -1)
            topHeights[i] = 0;

    // Update max diameter with the path through this node
    // Check if passing through this node gives a better diameter
    // This is sum of the two largest child heights
    maxDiameter = max(maxDiameter, topHeights[1] + topHeights[2]);

    // Return the max diameter and height of this subtree
    return make_pair(maxDiameter, topHeights[2]);
}

// ----------------------------------------------------------------------------------------------------

//// Tree Isomorphism and Canonical Form ??

// General Method: compare(object1, object2) -> Canonical(object1) == Canonical(object2)
// Canonical Form => To compare objects that may look different but are logically equivalent.

/*
 * Graph (1-2, 1-3) and root 1
 * 			1
 * 		2		3
 *
 * 		2 is () and 3 is ()
 * 		1 is ( () () )
 *
 *
 * Graph (1-2, 1-3, 4-1, 4-5) and root 4
 *
 *
 *
 * 		5
 * 	2		3
 * 		4		1
 *
 * 		2, 3, and 5 are ()
 * 		1 is ( () () )
 * 		4 is ( ( () () )  () )
 */

string treeCanonicalForm(int node, int parent) {
    // Vector to store the string representations of each child subtree
    vector<string> childrenForms;

    // Traverse all adjacent nodes (children)
    for (int child : adjList[node]) {
        // if child Does not Reach his Destination ?
        if (child != parent) {
            // Recurse into the child and get its subtree canonical form
            childrenForms.push_back(treeCanonicalForm(child, node));
        }
    }

    // Sort the children's forms so the order doesn't affect the result
    sort(childrenForms.begin(), childrenForms.end());

    // Construct the representation of this node
    string form = "(";
    for (const string& childForm : childrenForms) {
        form += childForm; // Append each child’s form
    }
    form += ")"; // Close this node's representation

    return form;
}

/*

The function getNodeCanonicalForm builds the canonical string for a node v,
based on the canonical forms of its children (subCan[v]).

It wraps all the child representations in "(...)" after sorting them
alphabetically to ensure consistency regardless of the order of children.

*/
string getNodeCanonicalForm(int v, vector<vector<string>> &subCan)
{
	string nodeRep = "(";

	// Sort the canonical forms of all child subtrees of node v
	sort(subCan[v].begin(), subCan[v].end());

	// Concatenate the sorted strings into one representation
	for (int i = 0; i < (int)subCan[v].size(); ++i)
		nodeRep += subCan[v][i];

	nodeRep += ")"; // Wrap in parentheses to mark this node

	return nodeRep;
}

string treeCanonicalForm2(vector<vector<int>>& adjList)
{
	int n = adjList.size();

	// 1. Prepare level one nodes: the leaves
	queue<int> LeafNodes;
	vector<int> deg(n, -1);                            // degree of each node
	int remainingNodes = n;                            // track how many nodes remain

	for (int i = 0; i < n; ++i) {
		if (adjList[i].size() <= 1)                    // leaf node: degree 0 or 1
			LeafNodes.push(i);
		else
			deg[i] = adjList[i].size();                // initialize degree
	}

	vector<vector<string>> subCan(n);                // store canonical forms of subtrees

	// 2. Shrink leaves level by level until only 1 or 2 nodes remain (tree centers)
	while (remainingNodes > 2) { // BFS-Like
		int sz = LeafNodes.size();

		while (sz--) {
			int v = LeafNodes.front();
			LeafNodes.pop();

			// Build this node's canonical representation
			string nodeRep = getNodeCanonicalForm(v, subCan);

			// Send its form to its parent (the only neighbor left)
			for (int j = 0; j < (int)adjList[v].size(); ++j) {
				int to = adjList[v][j];
				subCan[to].push_back(nodeRep);

				// Reduce neighbor's degree; if it becomes a leaf, add to queue
				if (--deg[to] == 1)
					LeafNodes.push(to);
			}
			// Every Time we Process Node We Remove it From Using --
			--remainingNodes;
		}
	}

	// 3. One or two nodes remain -> the center(s) of the tree
	int v1 = LeafNodes.front(); LeafNodes.pop();
	int v2 = LeafNodes.empty() ? -1 : LeafNodes.front(); // maybe 1 center or 2

	// Get the Canonical Representation for Each of the Nodes
	string str1 = getNodeCanonicalForm(v1, subCan);
	string str2 = (v2 == -1) ? "" : getNodeCanonicalForm(v2, subCan);

	if (v2 == -1)
		return str1; // Only 1 center -> tree's canonical form is its representation

	// 4. If there are 2 centers, test both orderings
	subCan[v1].push_back(str2);
	subCan[v2].push_back(str1);

	return min(getNodeCanonicalForm(v1, subCan), getNodeCanonicalForm(v2, subCan));
}

// ----------------------------------------------------------------------------------------------------

////// Shortest Path Algorithms ??

/*
 * All Pairs Shortest Path -> APSP
 * Single Source Shortest Path -> SSSP
*/

const int OO = (int)1e6;

const int MAXFW = 20;
int dp[MAXFW+1][MAXFW][MAXFW];
int path[MAXFW][MAXFW] {-1};
int nodesno; // number of nodes

// Cyclic Recurrence ???
// Purpose: Compute shortest path from i to j using recursion.
// Very inefficient due to exponential complexity and recomputing subproblems.
int shortestPath (vector<vector<int>>& adj, int i, int j)
{
    int n = adj.size();

    // Initial direct path distance from i to j
    int mn = adj[i][j];

    for (int k = 0; k < n; ++k)
        if (k != i && k != j)
            // Try going through an intermediate node k
            mn = min(mn, shortestPath(adj, i, k) + shortestPath(adj, k, j));

    return mn; // Return shortest found path
}

// -----------------------------------------------------------------------

//// 1. All Pairs Shortest Path -> APSP

// 1.1. Floyd-Warshall Algorithm -> APSP

// Recurrence Redefinition
// Floyd-Warshall recurrence to compute shortest paths via at most k nodes.
// Still inefficient recursively;
int Floyd (vector<vector<int>>& adj, int i, int j, int k)
{
    if (k == 0) { return adj[i][j]; }

    return min(Floyd(adj, i, j, k-1), Floyd(adj, i, k, k-1) + Floyd(adj, k, j, k-1));
}

// Memoized Floyd-Warshall in Order of O(n^3) (Dynamic Programming)
// Memoized version of Floyd-Warshall using 3D DP array dp[k][i][j].
// Each dp[k][i][j] = shortest path from i to j using nodes {0...k}.
void Floyd1(vector<vector<int>>& adj)
{
    int n = adj.size();

    // Initialize base case: shortest paths with no intermediate nodes
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            dp[0][i][j] = adj[i][j];

    // Add nodes one by one as possible intermediate nodes
    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                if (dp[k][i][k] < OO && dp[k][k][j] < OO)
                    dp[k+1][i][j] = min(dp[k+1][i][j], dp[k][i][k] + dp[k][k][j]);
}

// In-place Floyd-Warshall (Standard)
// Most efficient Floyd-Warshall.
// Updates the adjacency matrix directly.
// Time complexity: O(n³).
void Floyd2 (vector<vector<int>>& adj)
{
    int n = adj.size();

    // an order lp(i, n) lp(j, n) lp(k, n)		is Wrong translation
    // an order lp(k, n) lp(i, n) lp(j, n) 		is Right translation

    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                if (adj[i][k] < OO && adj[k][j] < OO)
                    adj[i][j] = min(adj[i][j], adj[i][k] + adj[k][j]);
}

// Define path arr, initialize it to -1, which means direct
// If path (i, j) has intermediate node k, then path[i][j] = k; means path from i to j pass with k
// Write a recursive function be like:
void BuildPath (int src, int dest)
{
    if (path[src][dest] == -1) {
        cout << src << " -> " << dest;
        return;
    }

    BuildPath(src, path[src][dest]);
    BuildPath(path[src][dest], dest);
}


//void BuildPath2 (int src, int dest)
//{
//    if (src != dest)
//        BuildPath2(src, prev[src][dest]);
//
//    cout << dest << " ";
//}

// Apps on Shortest Path Algorithms with --> Floyd Warshall <-- ????

// Converts the graph into a reachability matrix.
// If there's any path from i to j, sets adj[i][j] = 1.
void TransitiveClosure(vector<vector<int>>& adj)
{
    int n = adj.size();

    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                // Easy -> if There is Path from i to j directly or from i to j through j
                adj[i][j] |= (adj[i][k] & adj[k][j]);
                // == adj[i][j] = adj[i][j] | (adj[i][k] & adj[k][j]);
}

// find path such that max value on road is minimum
void MiniMax (vector<vector<int>>& adj)
{
    int n = adj.size();

    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                adj[i][j] = min(adj[i][j], max(adj[i][k], adj[k][j]));
}

// find path such that min value on road is maximum
void MaxiMin (vector<vector<int>>& adj)
{
    int n = adj.size();

    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                adj[i][j] = max(adj[i][j], min(adj[i][k], adj[k][j]));
}

// Must Be -> no cycles. => Tries to maximize distances along directed paths.
void longestPathDAG(vector<vector<int>>& adj)
{
    int n = adj.size();

    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                adj[i][j] = max(adj[i][j], max(adj[i][k], adj[k][j]));
}

// adj[i][j] = number of paths from i to j.
// Useful for DAGs or graphs with no cycle through the same node.
void countPaths (vector<vector<int>>& adj)
{
    int n = adj.size();

    for(int k = 0; k < n; ++k)
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                adj[i][j] += adj[i][k] * adj[k][j];
}

// If any diagonal is negative, there’s a negative cycle.
bool isNegativeCycle(vector<vector<int>>& adj)
{
    int n = adj.size();

    for(int i = 0; i < n; ++i)
        if(adj[i][i] < 0)
            return true;
    return false;
}

// Checks if there's a negative cycle on the path from src to dest.
bool anyEffectiveCycle(vector<vector<int>>& adj, int src, int dest)
{
    int n = adj.size();

    for(int i = 0; i < n; ++i)
        if(adj[i][i] < 0 && adj[src][i] < OO && adj[i][dest] < OO)
            return true;
    return false;
}

/*
 * When Graph is negative, it makes a lot of effects and changes:
     * Shortest <-> Longest
     * Postive Cycle <-> Negative Cycle
     * Minimax <-> Maximin
*/

// Graph Diameter = longest shortest path.
// Most Commonly Used With Floyd
int graphDiameter (vector<vector<int>>& adj)
{
    int n = adj.size();

    Floyd2(adj);  // First compute all-pairs shortest paths

    int mx = 0;

    for(int i = 0; i < n; ++i)
        for(int j = 0; j < n; ++j)
            if (adj[i][j] < OO)
                mx = max(mx, adj[i][j]);

    return mx;
}

// Strongly Connected Components (SCC) ??
// SCC Works only on Directed Graphs ??
// Strongly Connected Nodes Together To From a Small Graphs (Called Component Graph) Connected Together ??
// Uses simple mutual reachability (transitive closure must be computed).
// Builds a condensed DAG of SCCs.
vector<vector<int>> StronglyConnectedComponents (vector<vector<int>>& adj)
{
    int n = adj.size();

    vector<int> comp(n, -1);
    int cnt = 0;

    for (int i = 0; i < n; ++i) if (comp[i] == -1) {
        comp[i] = cnt++;

        for(int j = 0; j < n; ++j)
            if(adj[i][j] < OO && adj[j][i] < OO)
                comp[j] = comp[i]; // i and j are mutually reachable
    }

    vector<vector<int>> compGraph(cnt, vector<int>(cnt));

    for(int i = 0; i < n; ++i)
        for(int j = 0; j < n; ++j)
            if(adj[i][j] < OO)
                compGraph[ comp[i] ][ comp[j] ] = 1; // Add edge in condensed graph

    return compGraph;
}

void printMatrix(const vector<vector<int>>& adj)
{
    int n = adj.size();

    int rows = adj.size(), cols = adj[0].size();
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (adj[i][j] >= OO)
                cout << "INF ";
            else
                cout << adj[i][j] << " ";
        }
        cout << '\n';
    }
}

// -----------------------------------------------------------------------

//// 2. Single Source Shortest Path -> SSSP

// 2.1. Dijkstra Algorithm -> SSSP

/*
* Facts:
*
* Single-source shortest-paths problem: From one source s, find SP to all other nodes
*
* To solve single-destination shortest-paths problem: Reverse edges direction = single-source problem.
*
* A shortest path between two vertices contains other shortest paths within it.
* 		E.g. SP(2, 7) = 2-4-3-8-7	-> SP(4, 8) = 4-3-8
*
* For a given source s, the set of shortest paths from s to other n-1 nodes, construct a tree, called SP tree
*
* In a graph of N nodes, longest path will have N-1 edges. If not it will have cycle, then not SP!
*
* A shortest path will never have a cycle (+ve or -ve)
*
* If there is a -ve cycle C, and s reaches C, and C reaches d -> The SP(s, d) = -OO
*
* Some algorithms could handle -ve cycles (e.g. Floyd, Bellman), Others Can't (e.g. Dijkstra)
*
* Relaxation is good! Say so far we go from (2, 7) = 20. We know too that (2, 3) = 5 and (3, 7) = 12
*
* 		Then we could RELAX path to take other way, then (2, 7) = min( (2, 7), (2, 3) + (3, 7) ) = 17
*/

/*
*  Say we have nonnegative weighted graph of n nodes, and a source node s. Could you find just the sp to 1 node.
*
*  Yes, pick smallest edge from the s!
*/

/*
* Say we have graph of n nodes. We want to remove node X, but we need the graph doesn't miss any information about paths!
*
* If node has A edges entering it, and B edges outing it -> Add A * B edges, then we don't miss any info.
*
* What if care with info according to only 1 certain node! Then add B edges only for this node.
*/

/*
* Dijkstra Algorithm:
*
* As long as remain nodes
* 		1- Pick non visited node with minimum cost
* 		2- Relax Graph using this node (as if node is removed and its info is distrusted to graph
*/

// Dijkstra1: Using Adjacency Matrix (O(n²))
// This version uses an adjacency matrix (adjMax) where adjMax[i][j] gives the weight of the edge from i to j.
// If there's no edge, we assume it's a large number (OO).
// Works well for small graphs or dense graphs.
// Brute-force Dijkstra.
int Dijkstra1 (vector<vector<int>>& adjMatrix, int src, int dest=-1)
{
    int n = adjMatrix.size();
    //         visited,    distance, and   path tracking arrays
    vector<int> vis(n, 0), distance(n, OO), prev(n, -1);

    distance[src] = 0;     // Distance from src to itself is 0

    while(true) {
        int val = OO, idx = -1;

        // Find the unvisited node with the smallest distance
        for (int i = 0; i < n; ++i) {
            if (!vis[i] && distance[i] < val) {
                val = distance[i];
                idx = i;
            }
        }

        // No more reachable nodes or destination reached
        if (idx == -1 || idx == dest) { break; }

        // Mark this node as visited
        vis[idx] = 1;

        // Relax all neighbors of idx
        for (int i = 0; i < n; ++i) {
            if (distance[i] > (val = distance[idx] + adjMatrix[idx][i])) {
                distance[i] = val;    // val = distance[idx] + adjMatrix[idx][i] ??
                prev[i] = idx;        // Relax -- Track Path ??
            }
        }
    }

    // If no dest found, return -1; else, return shortest distance
    return dest == -1 ? -1 : distance[dest];
}


// Dijkstra2: Using Priority Queue and Adjacency List (O(E log V))
// Greedily picks the closest unvisited node.
// Relaxes its neighbors: If the path through the current node is shorter, update the distance.
// Priority Queue version avoids scanning all nodes each time -> more efficient.

struct Edge
{
    int from_node, to_node, weight;

    Edge(int from, int to, int w): from_node(from), to_node(to), weight(w) {};

    // Needed for priority queue (min-heap by weight)
    bool operator < (const Edge & e) const {
        // priority_queue by default is a max-heap, but weight > e.weight flips it to act like a min-heap.
        // So smallest weight will be at the top.
        // smallest weight has highest priority (min-heap)
        return weight > e.weight;  // smaller weights come first.
    }
};

int Dijkstra2 (vector<vector<Edge>>& adjList, int src, int dest=-1)
{
    int n = adjList.size();
    vector<int> distance(n, OO), prev(n, -1);

    distance[src] = 0;   // Distance from src to itself is 0

    // priority_queue<Edge> is a min-heap as we Use <Edge>
    // Priority queue to always process the closest node
    priority_queue<Edge> pq;

    // Push source node with distance 0
    pq.push(Edge(-1, src, 0));
    // from = -1 -> there's no parent of the source.
    // to = src -> start from the source.
    // w = 0 -> distance is 0.

    while (!pq.empty()) {
        Edge e = pq.top();
        pq.pop();

        // Skip if we have already found a better way
        // If the path we just popped has greater cost than the already known path -> skip it
        // (we’ve already visited this node with a better path).
        if (e.weight > distance[e.to_node]) { continue; }

        // Store path (for reconstruction)
        // We’re saying “I reached node e.to_node from node e.from_node”.
        prev[e.to_node] = e.from_node;

        // Explore all neighbors of the current node
        // Go through each neighbor of the current node e.to_node.
        for (Edge neighbor : adjList[e.to_node]) {
            if (distance[neighbor.to_node] > distance[e.to_node] + neighbor.weight) {
                distance[neighbor.to_node] = distance[e.to_node] + neighbor.weight;
                pq.push(Edge(neighbor.from_node, neighbor.to_node, distance[neighbor.to_node]));
            }
        }
    }

    // If a dest is given, return the distance to it.
    return dest == -1 ? -1 : distance[dest];
}

// Dijkstra Using pq But More Simple Without Using Using Edge Struct ??
int Dijkstra3(vector<vector<pair<int, int>>>& adj, int src, int dest=-1)
{
    int n = adj.size();
    vector<int> distance(n, OO), prev(n, -1);

    // This is a min-heap priority queue where each element is a pair<int, int>:
    //    - First element = distance
    //    - Second element = node
    // Normally, priority_queue in C++ is a max-heap — it gives you the largest element first.
    // But for Dijkstra’s algorithm, we want a min-heap,
    // because we want to always process the node with the smallest current distance first.
    priority_queue<
        pair<int, int>,              // the type of elements (distance, node)
        vector<pair<int, int>>,      // the container (default is vector)
        greater<>                    // comparison: makes it a min-heap instead of max-heap
    > pq;

    distance[src] = 0;               // Distance from src to itself is 0

    // this means "start from src, with distance 0".
    pq.push({0, src});  // {distance, node}

    while (!pq.empty()) {
        // Get the node u with the smallest known distance d so far.
        //  dis. node
        auto [d, u] = pq.top();
        pq.pop();

        // Skip if we have already found a better way
        // If the path we just popped has greater cost than the already known path -> skip it
        // (we’ve already visited this node with a better path).
        if (d > distance[u]) { continue; }

        // Traverse All Neighbors
        // v is a neighbor of u, and w is the edge weight from u -> v.
        for (auto [v, w]: adj[u]) {
            if (distance[v] > distance[u] + w) {
                distance[v] = distance[u] + w;
                prev[u] = u;
                pq.push({distance[v], v});
            }
        }
    }

    return dest == -1 ? -1 : distance[dest];
}

// -----------------------------------------------------------------------

// 2.2. Bellman-Ford Algorithm -> SSSP


// Function to perform relaxation (Bellman-Ford core logic)
// It runs up to n+1 iterations to detect negative cycles
// Returns true if a negative weight cycle is detected
bool BellmanFordProcessing (vector<Edge>& edgeList, int n, vector<int>& dist, vector<int>& prev)
{
    vector<int> pos(n, -1);  // Position of the edge used to reach a node

    // Loop up to n+1 times: one extra to check for negative cycles
    for (int it = 0; it <= n; ++it) {
        bool updated = false;  // Will become true if any edge is relaxed

        // Try relaxing all edges
        for (int j = 0; j < (int)edgeList.size(); ++j) {
            Edge& neighbor = edgeList[j];

            // Skip if the source node has "infinite" distance (not reachable yet)
            if (dist[neighbor.from_node] >= OO || neighbor.weight >= OO) { continue; }

            // Relaxation step: check if going through 'neighbor.from' to 'neighbor.to' is shorter
            if (dist[neighbor.to_node] > dist[neighbor.from_node] + neighbor.weight) {
                dist[neighbor.to_node] = dist[neighbor.from_node] + neighbor.weight;  // Update distance
                prev[neighbor.to_node] = neighbor.from_node;       // Update the parent (for path tracking)
                pos[neighbor.to_node] = j;                         // Store edge index
                updated = true;

                // On the nth iteration (extra one), if any update happens,
                // that means a negative cycle exists!
                if (it == n) { return true; }
            }
        }

        // No edge was updated in this iteration -> distances are finalized
        if (!updated) { break; }
    }

    // No negative weight cycle detected
    return false;
}

// Main Bellman-Ford function
// Returns a pair: (shortest distance from src to dest, hasNegativeCycle)
pair<int, bool> BellmanFord1 (vector<Edge>& edgeList, int n, int src, int dest)
{
    // Initialize distances to "infinity" and previous nodes to -1
    vector<int> dist(n, OO), prev(n, -1);

    // Distance from source to itself is 0
    dist[src] = 0;

    // Run the relaxation process to update distances
    bool hasNegativeCycle = BellmanFordProcessing(edgeList, n, dist, prev);

    // Return both the final distance and the status of negative cycle
    return make_pair(dist[dest], hasNegativeCycle);
}

vector<int> BellmanFord2(int V, vector<vector<int>>& edges, int src)
{
    // Initially distance from source to all other vertices is not known(Infinite).
    vector<int> dist(V, OO);

    dist[src] = 0;

    // Relaxation of all the edges V times, not (V - 1) as we
    // need one additional relaxation to detect negative cycle
    for (int i = 0; i < V; ++i) {
        for (vector<int> edge: edges) {
            int u = edge[0];
			int v = edge[1];
			int wt = edge[2];

            if (dist[u] != OO && dist[v] > dist[u] + wt) {
                // If this is the Vth relaxation, then there is a negative cycle
                if (i == V - 1) { return {-1}; }

                // Update shortest distance to node v
                dist[v] = dist[u] + wt;
            }
        }
    }

    return dist;
}

// ----------------------------------------------------------------------------------------------------

//// Minimum Spanning Trees ??

// 1. Prim's Algorithm ?

// Find MST value & edges. adjMax is initialized by OO
// Prim's MST using Adjacency Matrix O(n^2)
pair<int, vector<Edge>> Prim_MST1 (vector<vector<int>>& adjMatrix)
{
    int n = adjMatrix.size();

    vector<int> dist(n, OO);   // dist[i] = min weight to connect i to MST
    vector<int> parent(n, -1);      // parent[i] = node used to connect i in MST
    vector<bool> inMST(n, false);   // whether node is already in MST
    vector<Edge> mstEdges;          // result edges

    int totalCost = 0;

    dist[0] = 0;  // Start from node 0

    for (int i = 0; i < n; ++i) {
        int u = -1;
        int minDistance = OO;

        // Find the non-MST node with the smallest distance
        for (int j = 0; j < n; ++j) {
            if (!inMST[j] && dist[j] < minDistance) {
                minDistance = dist[j];
                u = j;
            }
        }

        if (u == -1) { break; }  // // The graph is Disconnected

        inMST[u] = true;         // Include node u in MST
        totalCost += dist[u];

        // If u has a parent, it means it's connected via an edge
        if (parent[u] != -1)
            mstEdges.emplace_back(Edge(parent[u], u, adjMatrix[parent[u]][u]));

        // Relax edges: update neighbors of u
        for (int v = 0; v < n; ++v) {
            if (!inMST[v] && adjMatrix[u][v] != 0 && dist[v] > adjMatrix[u][v]) {
                dist[v] = adjMatrix[u][v];
                parent[v] = u;
            }
        }
    }

    // Not Connected ??
    if ((int)mstEdges.size() != n - 1) { return {OO, {}}; }
//    if ((int)mstEdges.size() != n - 1) { return make_pair(OO, vector<Edge>()); }

    return make_pair(totalCost, mstEdges);
}

// Prim's MST using Adjacency List + Min-Heap ??
pair<int, vector<Edge>> Prim_MST2 (vector<vector<Edge>>& adjList)
{
    int n = adjList.size();

    vector<bool> inMST(n, false);    // whether node is already in MST
    vector<Edge> mstEdges;

    priority_queue<Edge> pq;

    int totalCost = 0;

    // Start with node 0, no parent, weight 0
    pq.push(Edge(-1, 0, 0));

    while (!pq.empty()) {
        Edge e = pq.top();
        pq.pop();

        int u = e.to_node;

        if (inMST[u]) { continue; }          // Already added to MST

        inMST[u] = true;

        totalCost += e.weight;

        // Add to MST (ignore dummy edge from -1)
        if (e.from_node != -1)
            mstEdges.push_back(e);

        // Explore all neighbors of u
        for (Edge& neighbor : adjList[u]) {
            if (!inMST[neighbor.to_node])
                pq.push(neighbor);  // Add edge to the heap
        }
    }

    if ((int)mstEdges.size() != n - 1)
        return {-1, {}}; // Graph is disconnected

    return {totalCost, mstEdges};
}

pair<int, vector<Edge>> Prim_MST3 (vector<vector<pair<int, int>>>& adj, int start=0)
{
    int n = adj.size();
    vector<bool> visited(n, false);
    vector<int> minEdge(n, OO), parent(n, -1);
    minEdge[start] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    pq.push({0, start});

    int totalCost = 0;
    vector<Edge> mstEdges;

    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();

        if (visited[u]) { continue; }

        visited[u] = true;

        totalCost += w;

        if (parent[u] != -1)
            mstEdges.emplace_back(parent[u], u, w);

        for (auto [v, weight] : adj[u]) {
            if (!visited[v] && weight < minEdge[v]) {
                minEdge[v] = weight;
                parent[v] = u;
                pq.push({weight, v});
            }
        }
    }

    if ((int)mstEdges.size() != n - 1)
        return {-1, {}}; // Graph is Disconnected

    return {totalCost, mstEdges};
}

// -----------------------------------------------------------------------

// 2. Kruskal's Algorithm ?

// Disjoint Set Data Structure To Construct Kruskal ??
class DSU
{
    vector<int> parent, ranking;
    int forests;

public:
    DSU (int n) {
        parent.resize(n);
        ranking.resize(n);

        forests = n;            // Number of The Current Forests ??

        for (int i = 0; i < n; ++i) {
            parent[i] = i;
            ranking[i] = 1;
        }
    }

    int find_set (int x) {
//        while (x != parent[x]) { x = parent[x]; }

        if (x == parent[x]) { return x; }
        return parent[x] = find_set(parent[x]);
    }

    void link (int x, int y) {
        if (ranking[x] > ranking[y]) { swap(x, y); }
        // Trick => Always Ensure That x is the Smallest ??

        parent[x] = y;

        if (ranking[x] == ranking[y]) { ranking[y]++; }
    }

    bool union_sets (int x, int y) {
        x = find_set(x), y = find_set(y);

        if (x != y) {
            link(x, y);
            forests--;              // After Merging 2 Forests ??
        }

        return x != y;
    }

    // *************** Other Utilities ***************

    int same_set (int x, int y) {
        return find_set(x) == find_set(y);
    }

    vector<vector<int>> connected_components () {
        vector<vector<int>> connected_list(parent.size());

        for (int i = 0; i < parent.size(); ++i)
            connected_list[find_set(i)].push_back(i);

        return connected_list;
    }
};

// Kruskal's Algo. To Find Single Node Shortest Path Using DSU and priority_queue ??
pair<int, vector<Edge>> Kruskal_MST1 (int n, vector<Edge>& edgeList)
{
    // sort(edgeList.begin(), edgeList.end()); // Sort edges by weight -> instead of priority_queue ??

    DSU dsu(n);
    vector<Edge> mstEdges;                     // Store MST Edges ??
    int totalCost = 0;
    priority_queue<Edge> pq;                // 1. Use priority_queue To Sort Edges ??

    for (int i = 0; i < edgeList.size(); ++i) { pq.push(edgeList[i]); }

    while (!pq.empty()) {
        Edge e = pq.top();
        pq.pop();

        // 2. If Added, Then Part of The Tree ??
        if (dsu.union_sets(e.from_node, e.to_node)) {
            totalCost += e.weight;
            mstEdges.push_back(e);
        }
    }

    if (mstEdges.size() != n - 1)
        return make_pair(-1, vector<Edge>());

    return make_pair(totalCost, mstEdges);
}

pair<int, vector<tuple<int, int, int>>> Kruskal_MST2(int n, vector<tuple<int, int, int>>& edges)
{
    // Sort edges by increasing weight ??
    sort(edges.begin(), edges.end(), [](auto& a, auto& b) {
        return get<2>(a) < get<2>(b);
    });

    DSU dsu(n);
    vector<tuple<int, int, int>> mstEdges;
    int totalCost = 0;

    // Traverse edges in sorted order
    for (auto& [u, v, w]: edges) {

        // Make sure that there is no cycle
        if (dsu.find_set(u) != dsu.find_set(v)) {
            dsu.union_sets(u, v);
            totalCost += w;
            mstEdges.emplace_back(u, v, w);
        }
    }

    if ((int)mstEdges.size() != n - 1)
        return {-1, {}}; // Graph is disconnected

    return make_pair(totalCost, mstEdges);
}

// ----------------------------------------------------------------------------------------------------

//// Eulerian (Euler) Path and Circuit

/*
 * Euler Path -> Is The Path that Uses Every Edge For Exactly Once ??
 * Euler Cycle -> Is The Cycle that Uses Every Edge For Exactly Once::
    (It Should Return To Its Starting Point) ??

 -> Observation Euler For Undirected Graphs ::
    * Euler Path: Start/End Nodes Must Have Odd Degrees, Others Must be With Even Degree ?
    * Euler Cycle: All Nodes Must Have Even Degrees ?

 -> Observation Euler For Directed Graphs ::
    * Euler Path:
        * Start Node: In-Degree[i] == Out-Degree[i] - 1 ==> Out-Degree[i] - In-Degree[i] == 1
        * End Node: In-Degree[i] == Out-Degree[i] + 1   ==> In-Degree[i] - Out-Degree[i] == 1
        * Other Nodes: In-Degree[i] == Out-Degree[i]
    * Euler Cycle: In-Degree == Out-Degree For All Nodes ??
*/

// 1. Undirected Euler Path / Cycle ??
// Hierholzer’s algorithm for Eulerian Path/Cycle in undirected graph
// adj[i][j] = number of edges between i and j
pair<int, vector<int>> UndirectedEuler (vector<vector<int>> adj)
{
    int n = adj.size();
    vector<int> degree(n, 0), path;
    int totalEdges = 0, startNode = -1;

    // Count degrees and edges
    for (int i = 0; i < n; ++i)
    for (int j = i; j < n; ++j) {
        if (i == j) {
            degree[i] += adj[i][j];
        } else {
            degree[i] += adj[i][j];
            degree[j] += adj[i][j];
        }
        totalEdges += adj[i][j];
    }

    // Find start node for Euler path/cycle
    vector<int> oddDegreeNodes;
    for (int i = 0; i < n; ++i) {
        if (degree[i] % 2 != 0)
            oddDegreeNodes.push_back(i);
        if (degree[i] > 0 && startNode == -1)
            startNode = i;
    }

    // Only 2 Odd Nodes -> Can Construct The Euler Path Let's Start ?
    if (oddDegreeNodes.size() == 2)
        startNode = oddDegreeNodes[0];

    // Hierholzer’s DFS
    // If Found any Loops for u ->
    // Re-construct The Path By Adding The Circular Path of u Instead Of it in the Real Path ???
    // function<void(int)> means "an object that can hold any callable thing that takes an int and returns void."
    function<void(int)> dfs = [&](int u) {
        for (int v = 0; v < n; ++v) {
            while(adj[u][v]) {
                adj[u][v]--;
                adj[v][u]--;
                dfs(v);
            }
        }
        path.push_back(u);
    };

    if (startNode == -1) return {0, {}};  // Empty graph

    // Not Empty Graph ??
    dfs(startNode);

    reverse(path.begin(), path.end());

    // Check if all edges are used
    if ((int)path.size() != totalEdges + 1)
        return {-2, {}}; // Not connected

    // Invalid if more than two odd degree vertices
    //               Euler Cycle                   Euler Path
    if (oddDegreeNodes.size() != 0 && oddDegreeNodes.size() != 2)
        return {-1, {}}; // Invalid Euler Cycle/Path ??

    return {oddDegreeNodes.empty() ? 0 : 1, path}; // 0 = cycle, 1 = path
}

// 2. Directed Euler Path / Cycle ??
// Hierholzer’s algorithm for Eulerian Path/Cycle in Directed graph
// adj[i][j] = number of edges between i and j
pair<int, vector<int>> DirectedEuler (vector<vector<int>> adj)
{
    int n = adj.size();
    vector<int> inDeg(n, 0), outDeg(n, 0), path;
    int totalEdges = 0, startNode = -1;

    // Calculate in-degrees and out-degrees
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v) {
            outDeg[u] += adj[u][v];
            inDeg[v] += adj[u][v];
            totalEdges += adj[u][v];
        }

    int startCount = 0, endCount = 0;

    for (int i = 0; i < n; ++i) {
        // For Start Node ??
        if (outDeg[i] - inDeg[i] == 1) {
            startNode = i;
            startCount++;
        }
        // For End Node ??
        else if (inDeg[i] - outDeg[i] == 1)
            endCount++;
        // For Other Nodes ??
        else if (inDeg[i] != outDeg[i])
            return {-1, {}}; // Invalid
    }

    // Number of Start and End Nodes Must Be Equal ??
    if ((startCount == 1 && endCount == 1) || (startCount == 0 && endCount == 0)) {
        if (startNode == -1) // Choose any non-zero out-degree node
            for (int i = 0; i < n && startNode == -1; ++i)
                if (outDeg[i] > 0) startNode = i;
    } else {
        return {-1, {}}; // Invalid
    }

    // Hierholzer’s DFS
    // If Found any Loops for u ->
    // Re-construct The Path By Adding The Circular Path of u Instead Of it in the Real Path ???
    // function<void(int)> means "an object that can hold any callable thing that takes an int and returns void."
    function<void(int)> dfs = [&](int u) {
        for (int v = 0; v < n; ++v) {
            if (adj[u][v] > 0){
                adj[u][v]--;
                dfs(v);
            }
        }
        path.push_back(u);
    };

    dfs(startNode);
    reverse(path.begin(), path.end());

    if ((int)path.size() != totalEdges + 1)
        return {-2, {}}; // Not connected

    return {(startCount == 1) ? 1 : 0, path}; // 0 = cycle, 1 = path
}

// ----------------------------------------------------------------------------------------------------

////// Strongly Connected Components (SCCs)

/*
 * SCCs in Directed Graphs =>
    - Every Pair of Nodes Can Reach Each Others
    - For every pair of nodes u and v in the component:
        -> you can reach v from u, and u from v
    - You Can't Add Extra Node To Them
    - Graph is SCG, if All Nodes are 1 SCC

*/

//// 1. Kosaraju's Algorithm O(E + V)

// Global ??
vector<vector<int>> adj;

// 2 DFS Calls. Easy To Code/Understand.

// Idea:
//     1. Do a DFS and push nodes on a stack as you finish them (like topological sort).
//     2. Reverse the graph.
//     3. Do DFS in stack order on the reversed graph. Each DFS will give one SCC.
// -> Why does this work?
//     Finishing times ensure we visit "sinks first". Reversing the graph makes those sinks sources,
//     so each DFS in the reversed graph finds a full SCC.
vector<vector<int>> compsKosaraju;
vector<bool> visitedKosaraju;
stack<int> order;
vector<vector<int>> rev_adj;
vector<int> compKos;

void dfs1(int u) {
    visitedKosaraju[u] = true;
    for (int v : adjList[u])
        if (!visitedKosaraju[v])
            dfs1(v);
    order.push(u);
}

void dfs2(int u, int id) {
    compKos[u] = id;
    compsKosaraju.back().push_back(u);
    for (int v : rev_adj[u])
        if (compKos[v] == -1)
            dfs2(v, id);
}

void runKosarajuSCC(int n) {
    visitedKosaraju.assign(n, false);
    compKos.assign(n, -1);
    compsKosaraju.clear();

    while (!order.empty()) order.pop();

    for (int i = 0; i < n; ++i)
        if (!visitedKosaraju[i])
            dfs1(i);

    rev_adj.assign(n, {});
    for (int u = 0; u < n; ++u)
        for (int v : adjList[u])
            rev_adj[v].push_back(u);

    while (!order.empty()) {
        int u = order.top(); order.pop();
        if (compKos[u] == -1) {
            compsKosaraju.emplace_back();
            dfs2(u, compsKosaraju.size() - 1);
        }
    }
}


//// 2. Tarjan Algorithm O(E + V)

// 1 DFS Only. Compute Also Brides and Articulation ??


// Idea:
//    Use DFS with timestamps. Maintain:
//       in[u]: discovery time of node u
//       low[u]: the lowest discovery time reachable from u
//    Use a stack to track the current DFS path. When low[u] == in[u],
//      it's the head of an SCC. Pop nodes from the stack until u.
vector<vector<int>> compsTarjan, DAGTarjan;
vector<int> lowLinkN, dfsN, compTarjan, inStack;
stack<int> stk;
int ndfsN ;

void TarjanDFS(int u) {
    dfsN[u] = lowLinkN[u] = ndfsN++;
    stk.push(u);
    inStack[u] = 1;

    for (int v : adjList[u]) {
        if (dfsN[v] == -1) {
            TarjanDFS(v);
            lowLinkN[u] = min(lowLinkN[u], lowLinkN[v]);
        } else if (inStack[v]) {
            lowLinkN[u] = min(lowLinkN[u], dfsN[v]);
        }
    }

    if (lowLinkN[u] == dfsN[u]) {
        compsTarjan.emplace_back();
        int node;
        do {
            node = stk.top(); stk.pop();
            inStack[node] = 0;
            compTarjan[node] = compsTarjan.size() - 1;
            compsTarjan.back().push_back(node);
        } while (node != u);
    }
}

void runTarjanSCC(int n) {
    dfsN.assign(n, -1);
    lowLinkN.assign(n, -1);
    inStack.assign(n, 0);
    compTarjan.assign(n, -1);
    compsTarjan.clear();
    ndfsN = 0;

    for (int i = 0; i < n; ++i)
        if (dfsN[i] == -1)
            TarjanDFS(i);
}

// Optional DAG Construction from Tarjan SCCs
vector<vector<int>> buildSCCDAG_Tarjan(int n) {
    DAGTarjan.assign(compsTarjan.size(), {});
    set<pair<int, int>> added;

    for (int u = 0; u < n; ++u)
        for (int v : adjList[u])
            if (compTarjan[u] != compTarjan[v]) {
                auto edge = make_pair(compTarjan[u], compTarjan[v]);
                if (!added.count(edge)) {
                    DAGTarjan[compTarjan[u]].push_back(compTarjan[v]);
                    added.insert(edge);
                }
            }

    return DAGTarjan;
}

//// 3. Warshall-based SCC O(n^3)
// This method is very slow, not usable for graphs with n > 500.
// Good for learning, not recommended for actual competitive or real applications.
// Floyd-Warshall-based SCC Detection and Component DAG Construction

const int MAX_N = 100;

void FloydWarshallBasedSCCs(bool reach[MAX_N][MAX_N], int n, bool compGraph[MAX_N][MAX_N], int& m) {
    // Step 1: Transitive Closure
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                reach[i][j] |= (reach[i][k] && reach[k][j]);

    // Step 2: Assign nodes to components
    vector<int> comp(n, -1);
    m = 0;

    for (int i = 0; i < n; ++i) {
        if (comp[i] == -1) {
            comp[i] = m++;
            for (int j = 0; j < n; ++j)
                if (reach[i][j] && reach[j][i])
                    comp[j] = comp[i];
        }
    }

    // Step 3: Build condensed graph
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j)
            compGraph[i][j] = 0;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (reach[i][j] && comp[i] != comp[j])
                compGraph[ comp[i] ][ comp[j] ] = 1;

    // Print SCCs
    cout << "\nFloyd-Warshall SCC Components:\n";
    for (int c = 0; c < m; ++c) {
        cout << "Component #" << c << ": ";
        for (int i = 0; i < n; ++i)
            if (comp[i] == c)
                cout << i << " ";
        cout << "\n";
    }

    // Print Condensed DAG
    cout << "\nCondensed DAG:\n";
    for (int i = 0; i < m; ++i) {
        cout << "SCC #" << i << " -> ";
        for (int j = 0; j < m; ++j)
            if (compGraph[i][j])
                cout << j << " ";
        cout << "\n";
    }
}

// ============================ UTILS ================================

void printSCCs(string label, const vector<vector<int>>& comps) {
    cout << label << ":\n";
    for (auto comp : comps) {
        sort(comp.begin(), comp.end());
        for (int node : comp)
            cout << node << " ";
        cout << '\n';
    }
    cout << "------------------------\n";
}

void printDAG(string label, const vector<vector<int>>& dag) {
    cout << label << " (Condensed DAG):\n";
    for (int u = 0; u < (int)dag.size(); ++u) {
        cout << "SCC #" << u << " -> ";
        for (int v : dag[u])
            cout << v << " ";
        cout << '\n';
    }
    cout << "------------------------\n";
}

// ========================== TEST RUNNER ============================

void runTestCase(int n, vector<pair<int, int>> edges) {
    // Build graph
    adjList.assign(n, {});
    for (auto [u, v] : edges)
        adjList[u].push_back(v);

    // Tarjan
    runTarjanSCC(n);
    printSCCs("Tarjan's SCCs", compsTarjan);
    auto dag1 = buildSCCDAG_Tarjan(n);
    printDAG("Tarjan's DAG", dag1);

    // Kosaraju
    runKosarajuSCC(n);
    printSCCs("Kosaraju's SCCs", compsKosaraju);
}

// ----------------------------------------------------------------------------------------------------

//// Graph Bridges (Bridges-Finding) Using Tarjan ???

// Bridge in Graphs, is Simply The EDGE that if removed -> increases the number of connected components of the graph.


const int MXN = 1000;
vector<int> adjBridge[MXN];
vector<pair<int, int>> bridges;
int dfsNBridge[MXN], lowLinkNBridge[MXN], ndfsNBridges;
int N;

void Find_Bridges(int u, int parent) {
    dfsNBridge[u] = lowLinkNBridge[u] = ++ndfsNBridges;

    for (int v : adjBridge[u]) {
        if (v == parent) continue;

        if (dfsNBridge[v] == 0) {
            Find_Bridges(v, u);
            lowLinkNBridge[u] = min(lowLinkNBridge[u], lowLinkNBridge[v]);

            if (lowLinkNBridge[v] > dfsNBridge[u]) {
                bridges.emplace_back(min(u, v), max(u, v));
            }
        } else {
            lowLinkNBridge[u] = min(lowLinkNBridge[u], dfsNBridge[v]);
        }
    }
}

void Run_Bridge_Finder() {
    bridges.clear();
    ndfsNBridges = 0;

    for (int i = 0; i < N; ++i) {
        dfsNBridge[i] = 0;
        lowLinkNBridge[i] = -1;
    }

    for (int i = 0; i < N; ++i)
        if (dfsNBridge[i] == 0)
            Find_Bridges(i, -1);

    sort(bridges.begin(), bridges.end());
}

void Clear_Graph() {
    for (int i = 0; i < N; ++i)
        adjBridge[i].clear();
}

// ----------------------------------------------------------------------------------------------------

//// Graph Articulation-Points (Cut Vertex) Using Tarjan ???

// Articulation-Points in Graphs, is Simply The NODE that if removed -> increases the number of connected components of the graph.

const int MX = 10000;
const int NOT_VISITED = -1;

vector<vector<int>> Graph;
stack<pair<int, int>> edgeStack;
set<int> articulationPoints;
int dfsNArt[MAX], lowLinkNArt[MAX];
bool visitedArt[MAX];
int timeCounterArt;
bool isRootArt;

void InitGraph (int n) {
    Graph.clear();
    Graph.resize(n);
    articulationPoints.clear();
    timeCounterArt = 0;
    isRootArt = false;

    fill(dfsNArt, dfsNArt + n, NOT_VISITED);
    fill(lowLinkNArt, lowLinkNArt + n, NOT_VISITED);
    fill(visitedArt, visitedArt + n, false);

    while (!edgeStack.empty()) { edgeStack.pop(); }
}

//Use BIConnectedComponents if:
//    You want both articulation points and edge groupings.
//    You care about the biconnected subgraphs (like blocks or 2-vertex-connected components).

void BIConnCompToFindArticulationPoints (int u, int parent)
{
    dfsNArt[u] = lowLinkNArt[u] = timeCounterArt++;
    visitedArt[u] = true;

    int children = 0;

    for (int v: Graph[u]) {
        if (v == parent) { continue; }

        if (dfsNArt[v] == NOT_VISITED) {
            edgeStack.push({u, v});
            ++children;

            BIConnCompToFindArticulationPoints(v, u);
            lowLinkNArt[u] = min(lowLinkNArt[u], lowLinkNArt[v]);

            // Articulation Point
            if ((parent == -1 && children > 1) || (parent != -1 && lowLinkNArt[v] >= dfsNArt[u])) {
                articulationPoints.insert(u);

                cout << "BCC: \n";

                pair<int, int> edge;

                do {
                    edge = edgeStack.top();
                    edgeStack.pop();

                    cout << edge.first + 1 << " " << edge.second + 1 << "\n";
                } while (!(edge.first == u && edge.second == v));

                cout << "\n--------------------------\n";
            }
        } else if (dfsNArt[v] < dfsNArt[u]) {
            // Back Edge ??
            edgeStack.push({u, v});
            lowLinkNArt[u] = min(lowLinkNArt[u], dfsNArt[v]);
        }
    }
}

void ComputeLowLinkOnly(int u, int parent) {
    dfsNArt[u] = lowLinkNArt[u] = timeCounterArt++;

    for (int v : Graph[u]) {
        if (dfsNArt[v] == NOT_VISITED) {
            ComputeLowLinkOnly(v, u);
            lowLinkNArt[u] = min(lowLinkNArt[u], lowLinkNArt[v]);
        } else if (v != parent) {
            lowLinkNArt[u] = min(lowLinkNArt[u], dfsNArt[v]);
        }
    }
}

// ----------------------------------------------------------------------------------------------------

//// 2-Satisfiability  ??
//  2-SAT (2-Satisfiability) — a special case of the Boolean satisfiability problem where each clause has exactly two literals.

// To understand 2-SAT better, first let us see what is Conjunctive Normal Form (CNF) or also known as Product of Sums (POS).
// CNF : CNF is a conjunction (AND) of clauses, where every clause is a disjunction (OR).
// Now, 2-SAT limits the problem of SAT to only those Boolean formula which are expressed as a CNF with every clause having only 2 terms(also called 2-CNF).
// F = (x1 ∨ x2) ∧ (x2 ∨ x1ˉ) ∧ (x1ˉ ∨ x2ˉ)

// Conjunction (∧) -> and  ,*********,  Disjunction (∨) -> or

// How is it solved efficiently?
// Unlike general SAT (which is NP-complete), 2-SAT can be solved in linear time using graph theory.
// 2-SAT Solver using SCC (Tarjan's Algorithm)

// Toggle literal between var and its negation
#define NOT(x) (1 ^ (x))

const int MAXX = 30 * 2 * 2 + 9;

int n, m, ndfsN2SAT;
vector<vector<int>> adjList2SAT, comps2SAT;
vector<int> inStack2SAT, lowLinkN2SAT, dfsN2SAT, comp2SAT, assigned_val, comp_root_node;
stack<int> stk2SAT;

// Tarjan's algorithm to find SCCs
void Tarjan2SAT (int node)
{
    lowLinkN2SAT[node] = dfsN2SAT[node] = ndfsN2SAT++;
    inStack2SAT[node] = 1;
    stk2SAT.push(node);

    for (int ch: adjList2SAT[node]) {
        if (dfsN2SAT[ch] == -1) {
            Tarjan2SAT(ch);
            lowLinkN2SAT[node] = min(lowLinkN2SAT[node], lowLinkN2SAT[ch]);
        } else if (inStack2SAT[ch]) {
            lowLinkN2SAT[node] = min(lowLinkN2SAT[node], dfsN2SAT[ch]);
        }
    }

    if (lowLinkN2SAT[node] == dfsN2SAT[node]) {
        comps2SAT.emplace_back();
        int x = -1;

        while (x != node) {
            x = stk2SAT.top(); stk2SAT.pop();
            inStack2SAT[x] = 0;
            comps2SAT.back().push_back(x);
            comp2SAT[x] = comps2SAT.size() - 1;
        }

        comp_root_node[comp2SAT[node]] = node;
    }
}

void SCC2SAT ()
{
    int adjSize = adjList2SAT.size();
    inStack2SAT.assign(adjSize, 0);
    lowLinkN2SAT.assign(adjSize, 0);
    dfsN2SAT.assign(adjSize, -1);
    assigned_val.assign(adjSize, -1);
    comp_root_node.assign(adjSize, -1);
    comp2SAT.assign(adjSize, -1);
    comps2SAT.clear();
    ndfsN2SAT = 0;

    for (int i = 0; i < adjSize; ++i)
        if (dfsN2SAT[i] == -1)
            Tarjan2SAT(i);
}

// Add Clause ( a OR b ) ??
void add_or (int a, int b) {
    adjList2SAT[NOT(a)].push_back(b);
    adjList2SAT[NOT(b)].push_back(a);
}

// Add clause (a OR b) AND (!a OR !b) ??
void add_or_not_both (int a, int b) {
    add_or(a, b);
    add_or(NOT(a), NOT(b));
}

// Force literal i to value b (true or false)
void force_value(int i, bool b) {
    if (b)
        adjList2SAT[NOT(i)].push_back(i);
    else
        adjList2SAT[i].push_back(NOT(i));
}

// Check if problem is solvable
bool is_solvable () {
    for (int i = 0; i < n; i += 2)
        if (comp2SAT[i] == comp2SAT[NOT(i)])
            return false;
    return true;
}

// Assign values based on component order
void assign_values () {

    int compsSZ = comps2SAT.size();
    vector<int> comp_assigned_value(compsSZ, -1);

    for (int i = 0; i < compsSZ; ++i) {
        if (comp_assigned_value[i] == -1) {
            comp_assigned_value[i] = 1;
            comp_assigned_value[comp2SAT[NOT(comp_root_node[i])]] = 0;
        }
    }

    for (int i = 0; i < n; ++i)
        assigned_val[i] = comp_assigned_value[comp2SAT[i]];
}


// ----------------------------------------------------------------------------------------------------

//// Maximum Flow (S-T Flow) === Minimum Cut ??

/*
 * What Is Max Flow?
     * In the maximum flow problem, you are given a Directed Graph where:
         * Each edge has a capacity (how much flow it can carry).

     * There's a source node s and a sink node t.
     * Maximum Flow From s To t ??

     ** Goal:
         * Find the maximum amount of flow that can go from source to sink, without violating:
            * Capacity constraints (flow ≤ capacity)
            * Flow conservation (incoming = outgoing at all nodes except source/sink)

    * The Minimum Cut is deeply connected to Max Flow, and both are part of the famous Max-Flow Min-Cut Theorem.
    * Max-Flow Min-Cut Theorem ==> (Max-Flow = Min-Cut)
        * Find a cut with the minimum total capacity across those edges.
        * The capacity of the cut is the total capacity of edges going from S to T.

    * Implementation ::
        * Loop: Find a Path -> Remove its Flow -> Add it To Reverse Arcs.

*/

const int MFlow = 700;
int cap[MFlow][MFlow];
int nMFlow;
int pathMFlow[MFlow];
int pathLength;
bool visitedMFlow[MFlow];

// Implement in anyway that get a path: DFS, BFS, Dijkstra...whatever
int getPath(int StartNode, int TargetNode, int curLen, int maxcap)
{
    pathMFlow[curLen] = StartNode;

    if (StartNode == TargetNode) {
        pathLength = curLen + 1;
        return maxcap;
    }

    int ret = 0;
    visitedMFlow[StartNode] = true;

    for (int i = 0; i < nMFlow; ++i) {
        if (visitedMFlow[i] || cap[StartNode][i] <= 0) { continue; }

        ret = getPath(i, TargetNode, curLen+1, min(maxcap, cap[StartNode][i]));

        if (ret > 0) { break; }
    }

    return ret;
}

int MaxFlow (int src, int sink)
{
    int total_flow = 0;

    while (true) {
        memset(visitedMFlow, 0, sizeof(visitedMFlow));

        // 1. Loop: Find a Path ??
        int newflow = getPath(src, sink, 0, INT_MAX);

        if (!newflow) { break; }  // once no more paths, STOP

        for (int i = 1; i < pathLength; ++i) {
            int m = pathMFlow[i - 1], n = pathMFlow[i];

            cap[m][n] -= newflow;    // 2. Remove its Flow ??
            cap[n][m] += newflow;    // 3. Add it To Reverse Arcs ??
        }
        total_flow += newflow;
    }

    return total_flow;
}

// ----------------------------------------------------------------------------------------------------

//// Maximum Bipartite Matching (MBM) ??

vector<vector<int>> adjMax;   // Bipartite graph adjacency: rows -> columns
vector<int> visBipar;              // Visited flags for columns during DFS
vector<int> colAssign;             // colAssign[j] = i means column j matched to row i
vector<int> rowAssign;             // rowAssign[i] = j means row i matched to column j

// Try to match row i with a column via DFS
bool canMatch (int i)
{
    for (int j = 0; j < adjMax[i].size(); ++j) {
        int col = adjMax[i][j];
        if (visBipar[col]) { continue; }
        visBipar[col] = 1;

        // If Column is Unmatched, or its current match can be reassign ??
        if (colAssign[col] == -1 || canMatch(colAssign[col])) {
            colAssign[col] = i;
            rowAssign[i] = col;
            return true;
        }
    }

    return false;
}

// Compute maximum bipartite matching using DFS (Hungarian Algorithm)
// Returns list of matched pairs: (row, col)
vector<pair<int, int>> bipartiteMatching ()
{
    vector<pair<int, int>> matches;

    int rows = adjMax.size();
    if (rows == 0) return matches;

    int cols = 0;
    for (auto& row: adjMax)
        for (int col: row)
            cols = max(cols, col + 1);  // Compute max column index

    colAssign.assign(cols, -1);
    rowAssign.assign(rows, -1);

    int maxMatch = 0;

    for (int i = 0; i < rows; ++i) {
        visBipar.assign(cols, 0);
        if (canMatch(i)) { maxMatch++; }
    }

    for (int j = 0; j < cols; ++j)
        if (colAssign[j] != -1)
            matches.emplace_back(colAssign[j], j); // row -> col

    return matches;
}

//// Another Method ??
// Hopcroft-Karp: High-Level Idea
// It improves on the DFS-based method by:
//    Finding multiple augmenting paths in one BFS-DFS phase.
//    Alternates between:
//       BFS: Builds a level graph from unmatched nodes.
//       DFS: Finds vertex-disjoint augmenting paths in parallel.

// Bipartite Graph Structure
//   Assume we have:
//      Left set of nodes: U
//      Right set of nodes: V

// You maintain:
//    pairU[u] = matched node in V, or -1
//    pairV[v] = matched node in U, or -1

const int INFHop = 1e9;
const int MAXHop = 1e4;

int nHop, mHop;   // nHop = size of left set (U), mHop = size of right set (V)
vector<vector<int>> adjHop;  // Adjacency list: adj[u] = list of v's
vector<int> distHop, pairU, pairV;

// BFS builds level graph from unmatched nodes in U
bool BFSHopcroftKarp ()
{
    queue<int> q;
    distHop.assign(nHop, INFHop);

    for (int u = 0; u < nHop; ++u) {
        if (pairU[u] == -1) {
            distHop[u] = 0;
            q.push(u);
        }
    }

    bool found = false;

    while (!q.empty()) {
        int u = q.front(); q.pop();

        for (int v: adjHop[u]) {
            if (pairV[v] == -1) {
                found = true;  // found free node in V
            } else if (distHop[pairV[v]] == INFHop) {
                distHop[pairV[v]] = distHop[u] + 1;
                q.push(pairV[v]);
            }
        }
    }

    return found;
}

// DFS attempts to build augmenting paths using level graph
bool DFSHopcroftKarp (int u)
{
    for (int v: adjHop[u]) {
        int pu = pairV[v];

        if (pu == -1 || (distHop[pu] == distHop[u] + 1 && DFSHopcroftKarp(pu))) {
            pairU[u] = v;
            pairV[v] = u;
            return true;
        }
    }

    distHop[u] = INFHop;
    return false;
}

int HopcroftKarp ()
{
    pairU.assign(nHop, -1);
    pairV.assign(mHop, -1);
    distHop.resize(nHop);

    int matching = 0;

    while (BFSHopcroftKarp()) {
        for (int u = 0; u < nHop; ++u) {
            if (pairU[u] == -1 && DFSHopcroftKarp(u)) {
                matching++;
            }
        }
    }

    return matching;
}


// ----------------------------------------------------------------------------------------------------

////// Minimum Cost Maximum Flow ??

// What is MCMF => If We Have Multiple Max Flow Take The One With The Min Cost ???

// In a flow network -> Each edge has:
//     A capacity (how much flow it can carry)
//     A cost per unit of flow
// Goal:
//     Send the maximum possible flow from source s to sink t, at the minimum total cost.

//// 1. Bellman Ford Algorithm to Find MCMF ??

bool BellmanFordMCMF (vector<Edge>& edges, int n, int src, vector<int>& dist, vector<int>& parent, vector<int>& edgeIndex)
{
    dist.assign(n, INT_MAX);
    parent.assign(n, -1);
    edgeIndex.assign(n, -1);

    dist[src] = 0;

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < edges.size(); ++j) {
            Edge& e = edges[j];

            if (dist[e.from_node] == INT_MAX || e.weight == INT_MAX) { continue; }

            if (dist[e.to_node] > dist[e.from_node] + e.weight) {
                dist[e.to_node] = dist[e.from_node] + e.weight;

                parent[e.to_node] = e.from_node;

                edgeIndex[e.to_node] = j;
            }
        }
    }

    // Check for negative cycles (optional for MCMF)
    for (Edge& e: edges) {
        if (dist[e.from_node] != INT_MAX && dist[e.to_node] > dist[e.from_node] + e.weight)
            return true;  // Negative Cycle Detected ??
    }

    return false;
}

pair<int, int> MinCostMaxFlow1 (vector<vector<int>> cap, vector<vector<int>> cost, int src, int sink)
{
    int n = cap.size();
    int maxFlow = 0, minCost = 0;

    while (true) {
        vector<Edge> edges;

        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                if (cap[u][v] > 0)
                    edges.emplace_back(u, v, cost[u][v]);

        vector<int> dist, parent, edgeIndex;
        bool hasPath = BellmanFordMCMF(edges, n, src, dist, parent, edgeIndex);

        if (dist[sink] == INT_MAX) { break; } // No More Augmenting Path ??

        // Find Bottleneck Capacity ??
        int flow = INT_MAX;
        for (int v = sink; parent[v] != -1; v = parent[v]) {
            int u = parent[v];
            flow = min(flow, cap[u][v]);
        }

        // Apply flow and update residual graph
        for (int v = sink; parent[v] != -1; v = parent[v]) {
            int u = parent[v];
            cap[u][v] -= flow;
            cap[v][u] += flow;
            minCost += flow * cost[u][v];
        }

        maxFlow += flow;
    }

    return { maxFlow, minCost };
}

//// 2. Dijkstra with Potentials (Fastest for MCMF) ??
// Time: O(F · E log V) using a priority queue.
// Correctly handles negative edge costs using potential re-weighting.

const int INFMCMF = 1e9;

struct EdgeMCMF {
    int to, rev, capacity, cost;
    EdgeMCMF(int to, int rev, int capacity, int cost)
        : to(to), rev(rev), capacity(capacity), cost(cost) {}
};

class MinCostMaxFlow2 {
public:
    int n;
    vector<vector<EdgeMCMF>> graph;
    vector<int> potential, dist, parent_node, parent_edge;

    MinCostMaxFlow2(int n): n(n), graph(n), potential(n), dist(n), parent_node(n), parent_edge(n) {}

    void addEdge (int u, int v, int cap, int cost) {
        graph[u].emplace_back(v, graph[v].size(), cap, cost);
        graph[v].emplace_back(u, graph[u].size()-1, 0, -cost);
    }

    // Dijkstra with Johnson potentials
    bool DijkstraMCMF (int src, int sink) {
        dist.assign(n, INFMCMF);
        parent_node.assign(n, -1);
        parent_edge.assign(n, -1);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

        dist[src] = 0;
        pq.emplace(0, src);

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();

            if (d > dist[u]) { continue; }

            for (int i = 0; i < graph[u].size(); ++i) {
                EdgeMCMF& e = graph[u][i];

                if (e.capacity > 0) {
                    int v = e.to;
                    int cost = e.cost + potential[u] - potential[v];  // reduced cost

                    if (dist[v] > dist[u] + cost) {
                        dist[v] = dist[u] + cost;
                        parent_node[v] = u;
                        parent_edge[v] = i;

                        pq.emplace(dist[v], v);
                    }
                }
            }
        }
        return dist[sink] != INFMCMF;
    }

    pair<int, int> getFlow(int src, int sink, int flowLimit = INFMCMF) {
        int flow = 0, cost = 0;
        potential.assign(n, 0);

        // Compute initial potentials using Bellman-Ford to handle negative edges
        for (int i = 0; i < n - 1; ++i) {
            for (int u = 0; u < n; ++u) {
                for (EdgeMCMF &e : graph[u]) {
                    if (e.capacity > 0)
                        potential[e.to] = min(potential[e.to], potential[u] + e.cost);
                }
            }
        }

        while (flow < flowLimit && DijkstraMCMF(src, sink)) {
            // Update potentials
            for (int i = 0; i < n; ++i)
                if (dist[i] < INFMCMF)
                    potential[i] += dist[i];

            // Find bottleneck
            int pushFlow = flowLimit - flow;
            for (int v = sink; v != src; v = parent_node[v]) {
                int u = parent_node[v];
                int ei = parent_edge[v];
                pushFlow = min(pushFlow, graph[u][ei].capacity);
            }

            // Apply flow
            for (int v = sink; v != src; v = parent_node[v]) {
                int u = parent_node[v];
                int ei = parent_edge[v];
                EdgeMCMF &e = graph[u][ei];
                e.capacity -= pushFlow;
                graph[v][e.rev].capacity += pushFlow;
                cost += pushFlow * e.cost;
            }

            flow += pushFlow;
        }

        return { flow, cost };
    }
};

// ----------------------------------------------------------------------------------------------------

////// Lowest Common Ancestor (LCA) ???

//// Suppose that we have 2 Nodes, Then I Need The Lowest Level Common Ancestor Between Them ??

const int MAXLCA = 1e5 + 5;
const int LOGMAX = 20;

vector<int> adjLCA[MAXLCA];
vector<vector<int>> treeLCA(MAXLCA);
int up[MAXLCA][LOGMAX];   // up[u][k] = 2^k-th ancestor of u
int depth[MAXLCA], parentLCA[MAXLCA];

// 1. Binary Lifting LCA Method (1) ??
// You are given a rooted tree with n nodes. Then you receive q queries. Each query consists of two nodes u and v. For each query, print the Lowest Common Ancestor of u and v.

void DFSLCA1 (int u, int parent)
{
    up[u][0] = parent;

    for (int k = 1; k < LOGMAX; ++k)
        up[u][k] = up[ up[u][k-1] ][k-1];

    for (int v: adjLCA[u]) {
        if (v == parent) { continue; }

        depth[v] = depth[u] + 1;

        DFSLCA1(v, u);
    }
}

int lift (int u, int k)
{
    for (int i = 0; i < LOGMAX; ++i)
        if (k & (1 << i))
            u = up[u][i];

    return u;
}

int LCA1 (int u, int v)
{
    if (depth[u] < depth[v]) { swap(u, v); }
    u = lift(u, depth[u] - depth[v]);

    if (u == v) { return u; }

    for (int i = LOGMAX - 1; i >= 0; --i) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }

    return up[u][0];
}

// 2. Binary Lifting LCA Method (2) ??

// DFS to compute depth and parent
void DFSLCA2(int u, int p = -1, int d = 0)
{
    parentLCA[u] = p;
    depth[u] = d;

    for (int v: treeLCA[u]) {
        if (v != p)
            DFSLCA2(v, u, d + 1);
    }
}

// Preprocessing: Fill up[][] using Binary Lifting
void Preprocessing (int n)
{
    memset(parentLCA, -1, sizeof(parentLCA));

    for (int i = 0; i < n; ++i)
        if (parentLCA[i] == -1)
            DFSLCA2(i, i);  // handle multiple components if needed

    for (int i = 0; i < n; ++i)
        up[i][0] = parentLCA[i];

    for (int j = 1; (1 << j) < n; ++j) {
        for (int i = 0; i < n; ++i) {
            if (up[i][j-1] != -1)
                up[i][j] = up[ up[i][j-1] ][j-1];
            else
                up[i][j] = -1;
        }
    }
}

// Query LCA of nodes u and v
int LCA2 (int n, int u, int v)
{
    if (depth[u] < depth[v])
        swap(u, v);

    // Lift u up to the depth of v
    int log = 0;
    while ((1 << (log + 1)) <= depth[u])
        ++log;

    for (int i = log; i >= 0; --i)
        if (depth[u] - (1 << i) >= depth[v])
            u = up[u][i];

    if (u == v)
        return u;

    // Lift both u and v until their ancestors match
    for (int i = log; i >= 0; --i) {
        if (up[u][i] != -1 && up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }

    return parentLCA[u];
}

// Compute shortest path length (number of nodes) from u to v
int shortestPathLCA(int n, int u, int v)
{
    int ancestor = LCA2(n, u, v);

    return depth[u] + depth[v] - 2 * depth[ancestor] + 1;
}

// 3. Euler Tour + RMQ (Segment Tree) for LCA ??
/*
Key Concepts of Euler Tour of a Tree:
    A DFS traversal where we record every entry and exit into a node.
    This creates an array called euler[] that has 2n - 1 entries for a tree with n nodes.
Depth Array:
    While doing the tour, we record the depth of each node at each point in the Euler array.
First Visit:
    For each node, record the first index where it appears in the Euler tour.
RMQ (Range Minimum Query):
    To get the LCA of nodes u and v, we:
    Get their first appearances in the Euler tour.
    Query the segment tree for the node with minimum depth between these appearances.

=> A Segment Tree is a powerful and versatile tree-based data structure used for efficiently handling range queries and range updates on an array.
     Its core idea is to represent an array as a tree, where each node in the tree corresponds to a segment (or range) of the original array.

Example ::
    Euler[]  = [1, 3, 1, 4, 1]
    Depth[]  = [0, 1, 0, 2, 0]
    First[1] = 0
    First[3] = 1
    First[4] = 3

*/

vector<vector<int>> treeLCARMQ;
vector<int> Euler, Depth, First;
vector<int> segtree;
int timerLCA = 0;

// Euler Tour DFS
void DFSLCA3 (int node, int par, int d)
{
    First[node] = Euler.size();
    Euler.push_back(node);
    Depth.push_back(d);

    for (int child: treeLCARMQ[node]) {
        if (child != par) {
            DFSLCA3(child, node, d + 1);
            Euler.push_back(node);  // Backtrack ??
            Depth.push_back(d);
        }
    }
}

// Build Segment Tree for RMQ over Depth[]
void BuildSegTree (int node, int l, int r)
{
    if (l == r) {
        segtree[node] = l;
    } else  {
        int mid = (l + r) / 2;

        BuildSegTree(2 * node, l, mid);            // Build Left Side of Segment Tree ?
        BuildSegTree(2 * node + 1, mid + 1, r);    // Build Right Side of Segment Tree ?

        int left = segtree[2 * node];
        int right = segtree[2 * node + 1];

        segtree[node] = (Depth[left] < Depth[right]) ? left : right;
    }
}

// Query Segment Tree for RMQ on Depth[] index
int RMQ (int node, int l, int r, int ql, int qr)
{
    if (qr < l || r < ql)
        return -1;

    if (ql <= l && r <= qr)
        return segtree[node];

    int mid = (l + r) / 2;
    int left = RMQ(2 * node, l, mid, ql, qr);
    int right = RMQ(2 * node + 1, mid + 1, r, ql, qr);

    if (left == -1) { return right; }
    if (right == -1) { return left; }

    return (Depth[left] < Depth[right]) ? left : right;
}

int LCA3 (int u, int v)
{
    int L = First[u];
    int R = First[v];

    // Ensure That L is The Small one ??
    if (L > R) { swap(L, R); }

    int idx = RMQ(1, 0, (int)Euler.size() - 1, L, R);

    return Euler[idx];
}

// ----------------------------------------------------------------------------------------------------

//// Heavy Light (Tree) Decomposition HLD ??

/*

What We'll Cover in HLD (Step-by-Step):
  1. Why HLD?
    Querying paths in trees with segment trees or binary lifting alone doesn't work well.
    HLD breaks the tree into paths so you can apply a segment tree on them.
  2. Key Concepts
    Heavy edge: the child with the largest subtree.
    Light edge: all other edges.
    We break the tree into disjoint chains using heavy edges.
  3. Core Components
    dfs_sz() — compute subtree sizes and identify heavy children.
    dfs_hld() — assign nodes to chains and record their position in a segment tree.
    Segment Tree — for path queries (sum, max, min, etc.)
    query(u, v) — walk up chains from u and v until they meet.
    update(u, val) — point or path update.

*/

// Original (elegant) source: http://codeforces.com/blog/entry/22072
// Heavy-light Decomposition to compute max query on path: http://www.spoj.com/problems/QTREE/

const int N_HLD = 1e4 + 9;
const int SEG_MAX = 32770 + 9;   //L = Ceil(log2(V)).  TREE_SIZE = 2 + (1<<(L+1))
int interval[SEG_MAX];
int mxV;   // Current # of Tree Nodes ??

// Range Max Query (RMQ) ??
struct SegmentTree {
    int idx, val, from, to;

    void init (int n) {
        mxV = n - 1;
        memset(interval, 0, n * sizeof(int));
    }

    // Initialize idx & val before update
    int update (int s = 0, int e = mxV, int p = 1) {
        if (s == e)
            return interval[p] = val;

        int mid = (s + e) / 2;
        if (idx <= mid)
            update(s, mid, 2 * p);
        else if (idx > mid)
            update(mid + 1, e, 2 * p + 1);

        return interval[p] = max(interval[2 * p], interval[2 * p + 1]);
    }

    // Initialize from & to before query
    int query (int s = 0, int e = mxV, int p = 1) {
        if (from <= s && to >= e)
            return interval[p];

        int mid = (s + e) / 2;
        if (to <= mid)
            return query(s, mid, 2 * p);
        if (from > mid)
            return query(mid + 1, e, 2 * p + 1);

        int a = query(s, mid, 2 * p);
        int b = query(mid + 1, e, 2 * p + 1);

        return max(a, b);
    }
};

const int isValueOnEdge = 1;   // switch to 0 for value on node
vector<vector<int>> treeHLD;   // Undirected Tree ??
// For Values on Edge ?
vector<vector<int>> treeEdgeIdx;
vector<int> edge_to;           // which end point used in directing the edge
vector<int> edge_cost;

struct HeavyLightDecompostion {
    int parentHLD[N_HLD], depthHLD[N_HLD], heavy[N_HLD], root[N_HLD], segTreePos[N_HLD];
    int queryRes;   // e.g. Max Value on Path
    SegmentTree segTree;

    int DFSHLD (int v) {
        int sz = 1, maxSubTree = 0;

        for (int k = 0; k < (int)treeHLD[v].size(); ++k) {
            int u = treeHLD[v][k], edgeIdx = treeEdgeIdx[v][k];

            if (u != parentHLD[v]) {
                edge_to[edgeIdx] = u;
                parentHLD[u] = v, depthHLD[u] = depthHLD[v] + 1;

                int childTreeSize = DFSHLD(u);
                if (childTreeSize > maxSubTree)
                    heavy[v] = u, maxSubTree = childTreeSize;

                sz += childTreeSize;
            }
        }
        return sz;
    }

    void BuildChains () {
        int n = treeHLD.size();
        memset(heavy, -1, n * sizeof(int));
        parentHLD[0] = -1, depthHLD[0] = 0;
        DFSHLD(0);

        // Connect chains to its root. Map chain to segment tree part
        for (int chainRoot = 0, pos = 0; chainRoot < n; ++chainRoot) {
            if (parentHLD[chainRoot] == -1 || heavy[parentHLD[chainRoot]] != chainRoot) {
                for (int j = chainRoot; j != -1; j = heavy[j])  // iterate on a chain
                    root[j] = chainRoot, segTreePos[j] = pos++;
            }
        }
        segTree.init(n);
    }

    void queryChain (int l, int r) {
        segTree.from = l, segTree.to = r;
        queryRes = max(queryRes, segTree.query());
    }

    int queryPath (int u, int v) {
        queryRes = 0;   // be careful from u = v for isValueOnEdge

        for (; root[u] != root[v]; v = parentHLD[root[v]]) {
            if (depthHLD[root[u]] > depthHLD[root[v]]) { swap(u, v); }

            queryChain(segTreePos[root[v]], segTreePos[v]);
        }

        if (depthHLD[u] > depthHLD[v]) { swap(u, v); }

        if (!isValueOnEdge || u != v)
            queryChain(segTreePos[u] + isValueOnEdge, segTreePos[v]);

        return queryRes;  // u = LCA Node ??
    }

    // For value on DIRECTED edge (f, t, value), call update_node(t, value)
    void updatePos (int treeNode, int value) {
        segTree.idx = segTreePos[treeNode], segTree.val = value;
        segTree.update();
    }
};

// ----------------------------------------------------------------------------------------------------

// ----------------------------------------------------------------------------------------------------


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(0);

////////// ************************************ Graphs ************************************

//////// ************ Graph Representation ************

////// *** 1. Adjacency List ***

//// ** 1.1. Undirected Unweighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjList(nodes);
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        // Undirected Graph ??
//        adjList[u].push_back(v);
//        adjList[v].push_back(u);
//    }
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << "Node : " << i << " => ";
//
//        for (int neighbor: adjList[i])
//            cout << neighbor << " ";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    map<int, vector<int>> adjList;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        adjList[u].push_back(v);
//        adjList[v].push_back(u);
//    }
//
//    for (auto &[node, neighbors]: adjList) {
//        cout << "Node : " << node << " => ";
//
//        for (auto neighbor: neighbors)
//            cout << neighbor << " ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

//// ** 1.2. Undirected Weighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<pair<int, int>>> adjList(nodes);
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjList[u].push_back({ v, w });
//        adjList[v].push_back({ u, w });
//    }
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << "Node: " << i << " => ";
//
//        for (auto &neighbor: adjList[i])
//            cout << "{ " << neighbor.first << ", " << neighbor.second << " } ";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??

//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    map<int, vector<pair<int, int>>> adjList;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjList[u].push_back({ v, w });
//        adjList[v].push_back({ u, w });
//    }
//
//    for (auto &[node, neighbors]: adjList) {
//        cout << "Node: " << node << " => ";
//
//        for (auto neighbor: neighbors)
//            cout << "{ "<< neighbor.first << ", " << neighbor.second << " } ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

//// ** 1.3. Directed Unweighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjList(nodes);
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        // Directed : Only Form u => v (OR) From v => u
//        adjList[u].push_back(v);
////        adjList[v].push_back(u);
//    }
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << "Node: " << i << " => ";
//
//        for (int neighbor: adjList[i])
//            cout << neighbor << " ";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    map<int, vector<int>> adjList;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        adjList[u].push_back(v);
////        adjList[v].push_back(u);
//    }
//
//    for (auto &[node, neighbors]: adjList) {
//        cout << "Node: " << node << " => ";
//
//        for (auto neighbor: neighbors)
//            cout << neighbor << " ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

//// ** 1.3. Directed Weighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<pair<int, int>>> adjList(nodes);
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        // Directed : Only Form u => v (OR) From v => u
//        adjList[u].push_back({ v, w });
////        adjList[v].push_back({ u, w });
//    }
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << "Node : " << i << " => ";
//
//        for (auto &neighbor: adjList[i])
//            cout << "{ " << neighbor.first << ", " << neighbor.second << " }";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    map<int, vector<pair<int, int>>> adjList;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjList[u].push_back({ v, w });
////        adjList[v].push_back({ u, w });
//    }
//
//    for (auto &[node, neighbors]: adjList) {
//        cout << "Node: " << node << " => ";
//
//        for (auto neighbor: neighbors)
//            cout << "{ " << neighbor.first << ", " << neighbor.second << " } ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

//// *** 2. Adjacency Matrix ***

// ** 2.1. Undirected Unweighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjMatrix(nodes, vector<int>(nodes, 0));
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        // Undirected Graph ??
//        adjMatrix[u][v] = 1;
//        adjMatrix[v][u] = 1;
//    }
//
//    cout << "   ";
//    for (int i = 0; i < nodes; ++i)
//        cout << i << " ";
//    cout << endl;
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << i << ": ";
//        for (int j = 0; j < nodes; ++j) {
//            cout << adjMatrix[i][j] << " ";
//        }
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??
//
//    int edges;
//    cin >> edges;
//
//    map<int, map<int, int>> adjMatrix;
//    set<int> nodes;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        adjMatrix[u][v] = 1;
//        adjMatrix[v][u] = 1;
//
//        nodes.insert(u);
//        nodes.insert(v);
//    }
//
//    cout << "   ";
//    for (int node: nodes)
//        cout << node << " ";
//    cout << endl;
//
//    for (auto i: nodes) {
//        cout << i << " ";
//        for (auto j: nodes)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

// ** 2.2. Undirected Weighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjMatrix(nodes, vector<int>(nodes, 0));
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjMatrix[u][v] = w;
//        adjMatrix[v][u] = w;
//    }
//
//    cout << "   ";
//    for (int i = 0; i < nodes; ++i)
//        cout << i << " ";
//    cout << endl;
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << i << ": ";
//
//        for (int j = 0; j < nodes; ++j)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??
//
//    int edges;
//    cin >> edges;
//
//    map<int, map<int, int>> adjMatrix;
//    set<int> nodes;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjMatrix[u][v] = w;
//        adjMatrix[v][u] = w;
//
//        nodes.insert(u);
//        nodes.insert(v);
//    }
//
//    cout << "   ";
//    for (int node: nodes)
//        cout << node << " ";
//    cout << endl;
//
//    for (auto i: nodes) {
//        cout << i << " ";
//        for (auto j: nodes)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

// ** 2.3. Directed Unweighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjMatrix(nodes, vector<int>(nodes, 0));
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        // Directed Graph ??
//        adjMatrix[u][v] = 1;
////        adjMatrix[u][v] = 1;
//    }
//
//    cout << "   ";
//    for (int i = 0; i < nodes; ++i)
//        cout << i << " ";
//    cout << endl;
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << i << ": ";
//
//        for (int j = 0; j < nodes; ++j)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??

//    int edges;
//    cin >> edges;
//
//    map<int, map<int, int>> adjMatrix;
//    set<int> nodes;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        adjMatrix[u][v] = 1;
////        adjMatrix[v][u] = 1;
//
//        nodes.insert(u);
//        nodes.insert(v);
//    }
//
//    cout << "  ";
//    for (int node: nodes)
//        cout << node << " ";
//    cout << endl;
//
//    for (auto i: nodes) {
//        cout << i << " ";
//        for (auto j: nodes)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

// ** 2.4. Directed Weighted Graphs **

//    // Constrained: Nodes -> Must Be From 0 To no Nodes, So Use Vector ??
//
//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjMatrix(nodes, vector<int>(nodes, 0));
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjMatrix[u][v] = w;
////        adjMatrix[v][u] = w;
//    }
//
//    cout << "   ";
//    for (int i = 0; i < nodes; ++i)
//        cout << i << " ";
//    cout << endl;
//
//    for (int i = 0; i < nodes; ++i) {
//        cout << i << ": ";
//
//        for (int j = 0; j < nodes; ++j)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ---------------------------------------------------------------

//    // Not Constrained: Nodes -> Would Be As You Like, So Use Map ??
//
//    int edges;
//    cin >> edges;
//
//    map<int, map<int, int>> adjMatrix;
//    set<int> nodes;
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v, w;
//        cin >> u >> v >> w;
//
//        adjMatrix[u][v] = w;
////        adjMatrix[v][u] = w;
//
//        nodes.insert(u);
//        nodes.insert(v);
//    }
//
//    cout << "   ";
//    for (int node: nodes)
//        cout << node << " ";
//    cout << endl;
//
//    for (auto i: nodes) {
//        cout << i << " ";
//        for (auto j: nodes)
//            cout << adjMatrix[i][j] << " ";
//
//        cout << endl;
//    }

// ----------------------------------------------------------------------------------------------------

//////// ************ Graph Traversal ************

////// *** 1. Depth First Search - DFS ***

//    cin >> nodes >> edges;
//    adjList.assign(nodes ,{});
//    visited.assign(nodes, false);
//    startTime.assign(nodes, -1);
//    finishTime.assign(nodes, -1);
//
//    for (int i = 0; i < edges; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        adjList[u].push_back(v);
////        adjList[v].push_back(u);
//    }
//
//    // Connected Components ??
//    cout << "Connected Components => " << countConnectedComponents() << endl;
//
//    // Edge Classification To Detect any Cycles ??
//    for (int i = 0; i < nodes; ++i)
//        if (startTime[i] == -1)
//            DFS_edgeClassification(i);
//
//    cout << "Any Cycle Detected => " << (hasCycle ? "Yes" : "No") << endl;
//
//    // Flood Fill ??
//    cin >> nRows >> nCols;
//    for (int i = 0; i < nRows; ++i)
//        for (int j = 0; j < nCols; ++j)
//            cin >> maze[i][j];
//
//    memset(vis, 0, sizeof(vis));
//    cnt = 0;
//
//    DFS_FloodFill_CntReachableCells(0, 0); // Start From Top Left at (0, 0)
//    cout << "Reachable Cells => " << cnt;


// ----------------------------------------------------------------------------------------------------

////// *** 2. Breadth First Search - BFS ***

//    int nodes, edges;
//    cin >> nodes >> edges;
//
//    vector<vector<int>> adjList(nodes);
//
//    for (int i = 0; i < edges; ++i) {
//        int from, to;
//        cin >> from >> to;
//
//        adjList[from - 1].push_back(to - 1); // Convert to 0-based index
//    }
//
//    // Get and print path from node 1 to node 5 (0-based: 0 to 4)
//    vector<int> path = BFSPath(0, 4, adjList);
//
//    for (int i = 0; i < path.size(); ++i)
//        cout << (path[i] + 1) << " "; // Output as 1-based
//    cout << endl;


// ----------------------------------------------------------------------------------------------------

//// Tree Diameter ??

//    int nodes;
//    cin >> nodes;
//
//    vector<vector<int>> adjList(nodes);
//
//    //                 # of Edges = Nodes - 1
//    for (int i = 0; i < nodes - 1; ++i) {
//        int u, v;
//        cin >> u >> v;
//
//        u--, v--;  // 0-based indexing
//
//        adjList[u].push_back(v);
//        adjList[v].push_back(u);
//    }
//
//    // Start DFS from node 0 (or any node in the tree)
//    pair<int, int> results = treeDiameter(0, -1, adjList);
////    pair<int, int> results = treeDiameter(3, -1, adjList);
//
//    cout << "Tree Diameter => " << results.first << endl;

// ----------------------------------------------------------------------------------------------------

////// Shortest Path Algorithms ??

//// 1. All Pairs Shortest Path -> APSP

// 1.1. Floyd-Warshall Algorithm -> APSP

//    // Construct The Graph ??
//    nodesno = 4;
//    vector<vector<int>> adj (nodesno, vector<int>(nodesno, OO));
//    for (int i = 0; i < nodesno; ++i) adj[i][i] = 0;
//
//    adj[0][1] = 3;
//    adj[0][3] = 7;
//    adj[1][0] = 8;
//    adj[1][2] = 2;
//    adj[2][0] = 5;
//    adj[2][3] = 1;
//    adj[3][0] = 2;
//
//    cout << "Original Adjacency Matrix:\n";
//    printMatrix(adj);
//
//    // Floyd-Warshall
//    auto fw = adj;
//    Floyd2(fw);
//    cout << "\nShortest Paths (Floyd-Warshall):\n";
//    printMatrix(fw);
//
//    // Transitive Closure
//    auto tc = fw;
//    for (int i = 0; i < nodesno; ++i)
//        for (int j = 0; j < nodesno; ++j)
//            tc[i][j] = (tc[i][j] < OO ? 1 : 0);
//    TransitiveClosure(tc);
//    cout << "\nTransitive Closure:\n";
//    printMatrix(tc);
//
//    // Graph Diameter
//    cout << "\nGraph Diameter: " << graphDiameter(fw) << '\n';
//
//    // Minimax
//    auto mnmx = adj;
//    MiniMax(mnmx);
//    cout << "\nMinimax Matrix:\n";
//    printMatrix(mnmx);
//
//    // Maximin
//    auto mxmn = adj;
//    MaxiMin(mxmn);
//    cout << "\nMaximin Matrix:\n";
//    printMatrix(mxmn);
//
//    // Call SCC on the shortest-path matrix
//    auto SCC = StronglyConnectedComponents(adj);
//    cout << "\nCondensed Graph (SCC DAG):\n";
//    printMatrix(SCC);


// --------------------------------------------------------------------------

//// 2. Single Source Shortest Path -> SSSP

// 2.1. Dijkstra Algorithm -> SSSP

//    int n = 4;
//
//    int src = 0, dest = 3;
//
//    // -----------------------
//    // Adjacency Matrix (for Dijkstra1)
//    vector<vector<int>> adjMatrix(n, vector<int>(n, OO));
//    adjMatrix[0][1] = 1;
//    adjMatrix[0][2] = 4;
//    adjMatrix[1][2] = 2;
//    adjMatrix[1][3] = 5;
//    adjMatrix[2][3] = 3;
//
//    // -----------------------
//    // Adjacency List with Edge struct (for Dijkstra2)
//    vector<vector<Edge>> adjListEdge(n);
//    adjListEdge[0].push_back(Edge(0, 1, 1));
//    adjListEdge[0].push_back(Edge(0, 2, 4));
//    adjListEdge[1].push_back(Edge(1, 2, 2));
//    adjListEdge[1].push_back(Edge(1, 3, 5));
//    adjListEdge[2].push_back(Edge(2, 3, 3));
//
//    // -----------------------
//    // Adjacency List with pair (for Dijkstra3)
//    vector<vector<pair<int, int>>> adjListPair(n);
//    adjListPair[0].push_back({1, 1});
//    adjListPair[0].push_back({2, 4});
//    adjListPair[1].push_back({2, 2});
//    adjListPair[1].push_back({3, 5});
//    adjListPair[2].push_back({3, 3});
//
//    // -----------------------
//    // Run all 3 versions
//    cout << "Dijkstra 1 (Matrix)    distance from " << src << " to " << dest << " => "
//         << Dijkstra1(adjMatrix, src, dest) << endl;
//
//    cout << "Dijkstra 2 (Edge + PQ) distance from " << src << " to " << dest << " => "
//         << Dijkstra2(adjListEdge, src, dest) << endl;
//
//    cout << "Dijkstra 3 (Pair + PQ) distance from " << src << " to " << dest << " => "
//         << Dijkstra3(adjListPair, src, dest) << endl;

// -----------------------------------------------------------------------

// 2.2. Bellman-Ford Algorithm -> SSSP

//    int n = 5;  // Number of nodes in the graph (0 to 4)
//    vector<Edge> edges;
//
//    // Add edges (from, to, weight)
//    edges.emplace_back(0, 1, 6);
//    edges.emplace_back(0, 3, 7);
//    edges.emplace_back(1, 2, 5);
//    edges.emplace_back(1, 3, 8);
//    edges.emplace_back(1, 4, -4);
//    edges.emplace_back(2, 1, -2);
//    edges.emplace_back(3, 2, -3);
//    edges.emplace_back(3, 4, 9);
//    edges.emplace_back(4, 2, 7);
//    edges.emplace_back(4, 0, 2);
//
//    int src = 0, dest = 2;
//
//    auto [distance, hasCycle] = BellmanFord1(edges, n, src, dest);
//
//    if (hasCycle)
//        cout << "Negative weight cycle detected!\n";
//    else
//        cout << "Shortest distance from " << src << " to " << dest << " is: " << distance << "\n";

// --------------------------------------------------

//    // Number of vertices in the graph
//    int V = 5;
//
//    // Edge list representation: {source, destination, weight}
//    vector<vector<int>> edges = {
//        {1, 3, 2},
//        {4, 3, -1},
//        {2, 4, 1},
//        {1, 2, 1},
//        {0, 1, 5}
//    };
//
//    // Define the source vertex
//    int src = 0;
//
//    // Run Bellman-Ford algorithm to get shortest paths from src
//    vector<int> ans = BellmanFord2(V, edges, src);
//
//    // Output the shortest distances from src to all vertices
//    cout << "Shortest Path From " << src << " To All Vertices::: " << endl;
//    for (auto dist: ans)
//        cout << dist << " -> ";

// ----------------------------------------------------------------------------------------------------

//// Minimum Spanning Trees ??

// 1. Prim's Algorithm ?

//    // Example graph with 4 nodes (0-based)
//    vector<vector<int>> adjMatrix = {
//        {0, 2, 0, 6},
//        {2, 0, 3, 8},
//        {0, 3, 0, 0},
//        {6, 8, 0, 0}
//    };
//
//    auto [cost1, edges1] = Prim_MST1(adjMatrix);
//    cout << "MST Cost (O(n^2)): " << cost1 << endl;
//
//    cout << "Edges in (O(n^2)) MST:\n";
//    for (Edge& e: edges1)
//        cout << e.from_node << " <---" << e.weight << "---> " << e.to_node << endl;
//
//    cout << endl << endl;
//
//    // Same graph as adjacency list
//    vector<vector<Edge>> adjList(4);
//    adjList[0].push_back(Edge(0, 1, 2));
//    adjList[0].push_back(Edge(0, 3, 6));
//    adjList[1].push_back(Edge(1, 0, 2));
//    adjList[1].push_back(Edge(1, 2, 3));
//    adjList[1].push_back(Edge(1, 3, 8));
//    adjList[2].push_back(Edge(2, 1, 3));
//    adjList[3].push_back(Edge(3, 0, 6));
//    adjList[3].push_back(Edge(3, 1, 8));
//
//    auto [cost2, edges2] = Prim_MST2(adjList);
//    cout << "MST Cost (O(E log V)): " << cost2 << endl;
//
//    cout << "Edges in (O(E log V)) MST:\n";
//    for (Edge& e: edges2)
//        cout << e.from_node << " <---" << e.weight << "---> " << e.to_node << endl;
//
//    cout << endl << endl;
//
//    int n = 4;
//    vector<vector<pair<int, int>>> adj(n);
//
//    // Undirected graph edges
//    adj[0].push_back({1, 2});
//    adj[0].push_back({3, 6});
//    adj[1].push_back({0, 2});
//    adj[1].push_back({2, 3});
//    adj[1].push_back({3, 8});
//    adj[2].push_back({1, 3});
//    adj[3].push_back({0, 6});
//    adj[3].push_back({1, 8});
//
//    auto [cost, edges] = Prim_MST3(adj);
//
//    cout << "MST Cost: " << cost << endl;
//
//    cout << "Edges in MST:\n";
//    for (auto& e : edges) {
//        cout << e.from_node << " <---" << e.weight << "---> " << e.to_node << endl;
//    }

// -----------------------------------------------------------------------

// 2. Kruskal's Algorithm ?

//    int n = 4; // Number of nodes
//
//    vector<Edge> edges1 = {
//        {0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {2, 3, 0}
//    };
//
//    auto [cost1, mst1] = Kruskal_MST1 (n, edges1);
//
//    cout << "MST cost: " << cost1 << endl;
//
//    cout << "Edges in MST:\n";
//    for (auto& e : mst1)
//        cout << e.from_node << " <---" << e.weight << "---> " << e.to_node << endl;
//
//    cout << endl << endl;
//
//    vector<tuple<int, int, int>> edges2 = {
//        {0, 1, 10}, {1, 3, 15}, {2, 3, 4}, {2, 0, 6}, {0, 3, 5}
//    };
//
//    auto [cost2, mst2] = Kruskal_MST2 (n, edges2);
//
//    cout << "MST cost: " << cost2 << endl;
//
//    cout << "Edges in MST:\n";
//    for (auto& [u, v, w] : mst2)
//        cout << u << " <---" << w << "---> " << v << endl;

// ----------------------------------------------------------------------------------------------------

//// Eulerian (Euler) Path and Circuit

// 1. Undirected Graph ??

//    cout << "************ Undirected Graph ************\n\n";
//
//    // Test 1: Eulerian Cycle
//    vector<vector<int>> adj1 = {
//        {0, 1, 1},
//        {1, 0, 1},
//        {1, 1, 0}
//    };
//
//    auto [status1, path1] = UndirectedEuler(adj1);
//    cout << "Status: " << status1 << "\nPath: ";
//    for (int x : path1) cout << x << " ";
//
//    cout << endl << endl;
//
//    // Test 2: Eulerian Path (not cycle)
//    vector<vector<int>> adj2 = {
//        {0, 1, 0, 1},
//        {1, 0, 1, 0},
//        {0, 1, 0, 1},
//        {1, 0, 1, 0}
//    };
//
//    auto [status2, path2] = UndirectedEuler(adj2);
//    cout << "Status: " << status2 << "\nPath: ";
//    for (int x : path2) cout << x << " ";
//
//    cout << endl << endl;
//
//    // Test 3: Disconnected
//    vector<vector<int>> adj3 = {
//        {0, 1, 0, 0},
//        {1, 0, 0, 0},
//        {0, 0, 0, 1},
//        {0, 0, 1, 0}
//    };
//
//    auto [status3, path3] = UndirectedEuler(adj3);
//    cout << "Status: " << status3 << "\nPath: ";
//    for (int x : path3) cout << x << " ";
//
//    cout << endl << endl;
//
//    // Test 4: Invalid (more than 2 odd degrees) -> Nodes 0, 1, 2 all odd degrees
//    vector<vector<int>> adj4 = {
//        {0, 1, 0},
//        {1, 0, 1},
//        {0, 1, 0}
//    };
//    adj4[0][2] = 1; adj4[2][0] = 1;
//
//    auto [status4, path4] = UndirectedEuler(adj4);
//    cout << "Status: " << status4 << "\nPath: ";
//    for (int x : path4) cout << x << " ";
//
//    cout << endl << endl;
//
//// 2. Directed Graph
//
//    cout << "************ Directed Graph ************\n\n";
//
//    // Test 5: Eulerian Cycle
//    vector<vector<int>> adj5 = {
//        {0, 1, 0},
//        {0, 0, 1},
//        {1, 0, 0}
//    };
//
//    auto [status5, path5] = DirectedEuler(adj5);
//    cout << "Status: " << status5 << "\nPath: ";
//    for (int x : path5) cout << x << " ";
//
//    cout << endl << endl;
//
//    // Test 6: Eulerian Path (not cycle)
//    vector<vector<int>> adj6 = {
//        {0, 1, 0},
//        {0, 0, 1},
//        {0, 0, 0}
//    };
//    auto [status6, path6] = DirectedEuler(adj6);
//    cout << "Status: " << status6 << "\nPath: ";
//    for (int x : path6) cout << x << " ";
//
//    cout << endl << endl;
//
//    // Test 7: Disconnected
//    vector<vector<int>> adj7 = {
//        {0, 1, 0},
//        {0, 0, 0},
//        {0, 0, 0}
//    };
//
//    auto [status7, path7] = DirectedEuler(adj7);
//    cout << "Status: " << status7 << "\nPath: ";
//    for (int x : path7) cout << x << " ";
//
//    cout << endl << endl;
//
//    // Test 8: Invalid (Bad in/out degrees)
//    vector<vector<int>> adj8 = {
//        {0, 1, 1},
//        {0, 0, 1},
//        {1, 0, 0}
//    };
//
//    auto [status8, path8] = DirectedEuler(adj8);
//    cout << "Status: " << status8 << "\nPath: ";
//    for (int x : path8) cout << x << " ";
//
//    cout << endl;

// ----------------------------------------------------------------------------------------------------

////// Strongly Connected Components (SCCs)
//// 1. Kosaraju's Algorithm O(E + V)
//// 2. Tarjan Algorithm O(E + V)

//    cout << "Test Case 1:\n";
//    runTestCase(7, {
//        {0, 1}, {1, 2}, {2, 0},
//        {3, 4}, {4, 5}, {5, 3},
//        {6, 6}
//    });
//
//    cout << "\n************************************\n";
//
//    cout << "Test Case 2:\n";
//    runTestCase(5, {
//        {0, 1}, {1, 2}, {2, 3}, {3, 4}
//    });
//
//    cout << "\n************************************\n";
//
//    cout << "Test Case 3:\n";
//    runTestCase(4, {
//        {0, 1}, {1, 2}, {2, 0}, {2, 3}
//    });

//    int n, e;
//    cin >> n >> e;
//
//    bool reach[MAX_N][MAX_N] = {};
//    bool compGraph[MAX_N][MAX_N] = {};
//    int m = 0;
//
//    // Read directed edges
//    for (int i = 0; i < e; ++i) {
//        int u, v;
//        cin >> u >> v;
//        reach[u][v] = 1;
//    }
//
//    // Run Floyd-Warshall based SCC algorithm
//    FloydWarshallBasedSCCs(reach, n, compGraph, m);

// ----------------------------------------------------------------------------------------------------

//// Graph Bridges (Bridges-Finding) Using Tarjan ???

//    // Number of nodes
//    N = 4;
//
//    // Clear graph before building it
//    Clear_Graph();
//
//    // Graph:
//    // 0 - 1 - 2
//    //     |
//    //     3
//
//    // Build the graph directly (undirected)
//    adjBridge[0].push_back(1);
//    adjBridge[1].push_back(0);
//
//    adjBridge[1].push_back(2);
//    adjBridge[2].push_back(1);
//
//    adjBridge[1].push_back(3);
//    adjBridge[3].push_back(1);
//
//    // Run bridge-finding algorithm
//    Run_Bridge_Finder();
//
//    // Output
//    cout << bridges.size() << " critical links" << endl;
//    for (const auto& bridge : bridges)
//        cout << bridge.first << " - " << bridge.second << endl;

// ----------------------------------------------------------------------------------------------------

//// Graph Articulation (Cut Vertex) Using Tarjan ???

//    int n = 10; // number of nodes
//    int links = 11;
//    InitGraph(n);
//
//    // Edges from the provided input
//    vector<pair<int, int>> inputEdges = {
//        {0, 1}, {1, 2}, {1, 3}, {2, 4}, {4, 3},
//        {3, 5}, {5, 6}, {5, 7}, {6, 7}, {7, 9}, {7, 8}
//    };
//
//    for (auto [u, v] : inputEdges) {
//        Graph[u].push_back(v);
//        Graph[v].push_back(u);
//    }
//
//    cout << "BIConnected Components and Articulation Points:\n\n";
//    for (int i = 0; i < n; ++i) {
//        if (!visitedArt[i]) {
//            isRootArt = true;
//            BIConnCompToFindArticulationPoints(i, -1);
//            // Print remaining BCC if any
//            if (!edgeStack.empty()) {
//                cout << "BCC:\n";
//                while (!edgeStack.empty()) {
//                    auto e = edgeStack.top(); edgeStack.pop();
//                    cout << e.first + 1 << " " << e.second + 1 << "\n";
//                }
//                cout << "-----\n";
//            }
//        }
//    }
//
//    cout << "\nArticulation Points:\n";
//    for (int ap : articulationPoints)
//        cout << ap + 1 << " ";
//    cout << "\n";

// ----------------------------------------------------------------------------------------------------

//// 2-Satisfiability 2-SAT  ??

//    // Test Case ::
//    // 3 3
//    // 0 1 1 0    // (¬x0 ∨ x1)
//    // 1 1 2 0    // (¬x1 ∨ x2)
//    // 2 1 0 0    // (¬x2 ∨ x0)
//
//    int vars, clauses;
//    cin >> vars >> clauses;
//    n = vars * 2; // each var and its negation
//
//    adjList2SAT.assign(n, {});
//
//    for (int i = 0; i < clauses; ++i) {
//        int x, not_x, y, not_y;
//        cin >> x >> not_x >> y >> not_y;
//        int a = 2 * x + not_x;
//        int b = 2 * y + not_y;
//        add_or(a, b);
//    }
//
//    // Run Tarjan to find SCCs
//    SCC2SAT();
//
//    if (!is_solvable()) {
//        cout << "UNSATISFIABLE\n";
//    } else {
//        assign_values();
//        cout << "SATISFIABLE\nAssignment:\n";
//        for (int i = 0; i < n; i += 2) {
//            // i = x, i^1 = ¬x
//            cout << "x" << (i / 2) << " = " << assigned_val[i] << "\n";
//        }
//    }

// ----------------------------------------------------------------------------------------------------

//// Maximum Flow (S-T Flow) === Minimum Cut ??

//    // Example Input:
//    // 6 nodes (0 to 5), source = 0, sink = 5
//    // Edges: from, to, capacity
//    nMFlow = 6;
//    vector<tuple<int, int, int>> edges = {
//        {0, 1, 16},
//        {0, 2, 13},
//        {1, 2, 10},
//        {2, 1, 4},
//        {1, 3, 12},
//        {2, 4, 14},
//        {3, 2, 9},
//        {4, 3, 7},
//        {3, 5, 20},
//        {4, 5, 4}
//    };
//
//    // Initialize capacity graph
//    memset(cap, 0, sizeof(cap));
//    for (auto [u, v, c] : edges) {
//        cap[u][v] = c;
//    }
//
//    int source = 0, sink = 5;
//
//    int result = maxFlow(source, sink);
//    cout << "Maximum Flow: " << result << endl;

// ----------------------------------------------------------------------------------------------------

//// Maximum Bipartite Matching ??

//    // Example: 3 rows, 4 columns
//    // Row 0 connects to col 0,1
//    // Row 1 connects to col 1,2
//    // Row 2 connects to col 2,3
//    adjMax = {
//        {0, 1},
//        {1, 2},
//        {2, 3}
//    };
//
//    vector<pair<int, int>> matches = bipartiteMatching();
//
//    cout << "Matched Pairs (row -> col):\n";
//    for (auto [r, c] : matches)
//        cout << r << " -> " << c << "\n";

//// Another Method ??
// Hopcroft-Karp: High-Level Idea

//    // Sample bipartite graph:
//    // U = {0, 1, 2}, V = {0, 1, 2, 3}
//    nHop = 3, mHop = 4;
//    adjHop = {
//        {0, 1},    // u0 connected to v0, v1
//        {1, 2},    // u1 connected to v1, v2
//        {2, 3}     // u2 connected to v2, v3
//    };
//
//    int maxMatching = HopcroftKarp();
//    cout << "Maximum Matching = " << maxMatching << endl;
//
//    for (int u = 0; u < nHop; ++u) {
//        if (pairU[u] != -1)
//            cout << "U[" << u << "] matched with V[" << pairU[u] << "]\n";
//    }

// ----------------------------------------------------------------------------------------------------

//// Minimum Cost Maximum Flow ??

//// 1. Bellman Ford Algorithm To Find MCMF ??
//
//    int n = 4;
//    vector<vector<int>> cap(n, vector<int>(n, 0));
//    vector<vector<int>> cost(n, vector<int>(n, 0));
//
//    // Sample graph:
//    // Node 0 -> 1, 2
//    // Node 1 -> 3
//    // Node 2 -> 3
//    cap[0][1] = 1;  cost[0][1] = 1;
//    cap[0][2] = 1;  cost[0][2] = 2;
//    cap[1][3] = 1;  cost[1][3] = 3;
//    cap[2][3] = 1;  cost[2][3] = 1;
//
//    auto [flow, costTotal] = MinCostMaxFlow1 (cap, cost, 0, 3);
//    cout << "Max Flow = " << flow << ", Min Cost = " << costTotal << endl;

//// 2. Dijkstra with Potentials (Fastest for MCMF)
//
//    int n = 4;
//    MinCostMaxFlow2 mcmf(n);
//
//    // 0 → 1 → 3
//    mcmf.addEdge(0, 1, 1, 1);
//    mcmf.addEdge(1, 3, 1, 3);
//
//    // 0 → 2 → 3
//    mcmf.addEdge(0, 2, 1, 2);
//    mcmf.addEdge(2, 3, 1, 1);
//
//    auto [flow, cost] = mcmf.getFlow(0, 3);
//
//    cout << "Max Flow = " << flow << ", Min Cost = " << cost << endl;

// ----------------------------------------------------------------------------------------------------

////// Lowest Common Ancestor (LCA) ??

//// 1. Binary Lifting LCA Method (1) ??
//
//    int n;
//    cin >> n;
//
//    // Read tree edges
//    for (int i = 0; i < n - 1; ++i) {
//        int u, v;
//        cin >> u >> v;
//        adjLCA[u].push_back(v);
//        adjLCA[v].push_back(u);
//    }
//
//    // Initialize depth of root
//    depth[0] = 0;
//
//    // Build Binary Lifting Table
//    DFSLCA1(0, 0);  // Root is 0, its parent is itself
//
//    // Query section
//    int q;
//    cin >> q;
//    while (q--) {
//        int u, v;
//        cin >> u >> v;
//        cout << "LCA(" << u << ", " << v << ") = " << LCA1(u, v) << endl;
//    }

//// 2. Binary Lifting LCA Method (2) ??
//
//    int n;
//    cin >> n;
//    for (int i = 0; i < n - 1; ++i) {
//        int u, v;
//        cin >> u >> v;
//        treeLCA[u].push_back(v);
//        treeLCA[v].push_back(u);
//    }
//
//    Preprocessing(n);
//
//    int q;
//    cin >> q;
//    while (q--) {
//        int u, v;
//        cin >> u >> v;
//        cout << "LCA(" << u << ", " << v << ") = " << LCA2(n, u, v) << endl;
//        cout << "Shortest path length = " << shortestPathLCA(n, u, v) << endl;
//    }

//// 3. Euler Tour + RMQ (Segment Tree) for LCA ??
//
//    int n;
//    cin >> n;
//    treeLCARMQ.assign(n, {});
//    First.assign(n, -1);
//
//    for (int i = 0; i < n - 1; ++i) {
//        int u, v;
//        cin >> u >> v;
//        treeLCARMQ[u].push_back(v);
//        treeLCARMQ[v].push_back(u);
//    }
//
//    DFSLCA3(0, -1, 0);
//
//    int m = Euler.size();
//    segtree.assign(4 * m, 0);
//    BuildSegTree(1, 0, m - 1);
//
//    int q;
//    cin >> q;
//    while (q--) {
//        int u, v;
//        cin >> u >> v;
//        cout << "LCA(" << u << ", " << v << ") = " << LCA3(u, v) << endl;
//    }

// ----------------------------------------------------------------------------------------------------

//// Heavy Light (Tree) Decomposition HLD ??

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        treeHLD.clear(), edge_cost.clear(), treeEdgeIdx.clear(), edge_to.clear();
        treeHLD.resize(n), edge_cost.resize(n - 1), treeEdgeIdx.resize(n), edge_to.resize(n - 1);

        for (int i = 0; i < n - 1; ++i) {
            int from, to, cost;
            cin >> from >> to >> cost;
            from--, to--;

            treeHLD[from].push_back(to), treeHLD[to].push_back(from);
            treeEdgeIdx[from].push_back(i), treeEdgeIdx[to].push_back(i);
            edge_cost[i] = cost;
        }

        HeavyLightDecompostion HLD;

        HLD.BuildChains();
        for (int i = 0; i < n - 1; ++i)
            HLD.updatePos(edge_to[i], edge_cost[i]);

//        Done -> 1
//        Query -> 2
//        Change -> 3

        string s;
        while (cin >> s && s != "DONE") {
            int a, b;
            cin >> a >> b;
            if (s == "QUERY")
                cout << HLD.queryPath(a - 1, b - 1) << '\n';
            else if (s == "CHANGE")
                HLD.updatePos(edge_to[a - 1], b);
        }
    }


// ----------------------------------------------------------------------------------------------------



// ----------------------------------------------------------------------------------------------------

    return 0;
}
