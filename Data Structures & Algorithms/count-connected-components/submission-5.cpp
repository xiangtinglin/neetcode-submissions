
// clang++ .\Test.cpp -std=c++17 -o Test.exe
// .\Test.exe

// #include <iostream>
// #include <vector>

// using namespace std;


/*
 [理解題目]
    # Return the number of connected components in the graph.
    # thoughts:
        1.延續之前DSU概念算出components
    # Sol:
        1.DSU 擅長處理「合併集合」
        2.但 DFS 可以實際走訪 component 內的所有節點。
        ->> 因此兩者用途不完全相同。
*/

/*
 [Disjoint Set Union(DSU) / Union-Find]
    T:  O(V + E * α(V))
        O(V) for new DSU物件: assign Root & Size
        O(E * 2 * α(V)) for iterating edges O(E): 
                call .unionMerger(): .find()-O(2 * α(V)), others: O(1)
    S:  O(V)
        O(2 * V) for assign containers: unionRoot, unionSize
        O(log V) worst-case recursion stack for find()
    (where V is the number of nodes, E is the number of edges, α is the amortized complexity)

    # thoughts:
        1.
*/

// DSU
class DSU {
    // initial- containers: unionRoot, unionSize. parameter: components
    vector<int> unionRoot;
    vector<int> unionSize;
    int components;
public:
    // 1.initial
    // 2.DSU initial instance
    DSU(int n) {
        unionSize.assign(n, 1); // 各自獨立
        unionRoot.resize(n); // 先給大小 ->> 避免後面指定index error
        components = n;
        for (int i = 0; i < n; i++) {
            unionRoot[i] = i;
        }
    }
    // 3.helper- .find()
    int find(int node) {
        if (unionRoot[node] != node) { // 如果不是自己 ->> 繼續找
            unionRoot[node] = find(unionRoot[node]); // 到底後延路返回賦值
        }
        return unionRoot[node];
    }
    // 4.helper- .unionMerger()
    void unionMerger(int n1, int n2) { // 此題不用判斷valid tree ->> void
        int r1 = find(n1), r2 = find(n2);
        if (r1 == r2) { // 同union ->> skip
            return;
        }
        // 不同 union ->> 開始處理
        if (unionSize[r1] < unionSize[r2]) {
            swap(r1, r2);
        }
        unionRoot[r2] = r1;
        unionSize[r1] += unionSize[r2];
        components--;
    }
    // 5.helper- .returnComponents()
    int returnComponents() {
        return components;
    }
};

// Sol
class Solution {
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        // 1.initial
        // 2.new DSU物件
        DSU dsu(n);
        // 3.regular func- iterate each edges
        for (auto& e : edges) {
            // (1)call .unionMerger() to merge & count components
            dsu.unionMerger(e[0], e[1]); // graph may have cycle ->> on need to check boolean
        }
        // 4.return components
        return dsu.returnComponents(); // 記得 components is private(can't be called directly)
    }
};



/*
 [DFS]
    T:  O(V + E).
        O(E) for iterating each edge to assign value
        O(V + E) for iterating each node to call dfs recursion
    S:  O(V + E).
        O((V + 2*E) + V) -> O(V + E) for containers: adj, visit
        O(V) for the recursion call stack in the worst case
    (where V is the number of nodes, E is number the edges)

    # thoughts:
        1.iterate each e : edges to get adj list
            ->> adj list is the base of dfs
        2.traversing all nodes to call dfs & count components
            (0)if visited then skip
            (1)每次從尚未拜訪的節點啟動一次 DFS，就 components++
            (1)deal with not visited components
                - mark node visited first
                - call DFS 拜訪該 component 的所有節點。
        3.return components
*/

// class Solution {
//     // initial containers, variables: adj, visit, components
//     vector<vector<int>> adj;
//     vector<bool> visit;
//     int components = 0;
// public:
//     int countComponents(int n, vector<vector<int>>& edges) {
//         visit.assign(n, false);
//         adj.assign(n, vector<int> {});
//         for (auto& e : edges) {
//             adj[e[0]].push_back(e[1]);
//             adj[e[1]].push_back(e[0]);
//         }

//         for (int i = 0; i < n; i++) {
//             if (visit[i]) {
//                 continue;
//             }
//             // unvisited below:
//             components++; // 進入 dfs前只要+1次
//             dfs(i); // adj、visit 是 Solution 的成員變數，成員函式可以直接存取
//         }
//         return components;
//     }

//     void dfs(int node) {
//         // unvisited below:
//         visit[node] = true; // update

//         /* 這題完全不需要特別判斷 isolated node。if (adj[node].empty())
//             如果 adj[node] 是空的，迴圈自然不會執行，DFS 就會直接結束 */

//         // 有 edges, call recursion
//         for (int a : adj[node]) {
//             if (visit[a]) {
//                 continue;
//             }
//             dfs(a);
//         }
//     }
// };



// int main() {
//     Solution sol;

//     int n;
//     vector<vector<int>> edges;

//     edges = {
//         {0, 1}, {0, 2}, {4, 5}, {8, 11}
//     };
//     cout << "[edges]: {";
//     string comma = "";
//     int minimumN = 0;

//     for (auto& e : edges) {
//         cout << comma << "{" << e[0] << ", " << e[1] << "}";
//         comma = ", ";
//         minimumN = max(minimumN, max(e[0], e[1]));
//     }
//     cout << "}" << endl;

//     cout << "[input the number of nodes]: ";
//     while (true) {
//         if (!(cin >> n)) {
//             if (cin.eof()) return -1;

//             cout << "Please enter an integer.\n";
//             cin.clear();
//             cin.ignore(numeric_limits<streamsize>::max(), '\n');
//             continue;
//         }
//         if (n < minimumN + 1 || ((n - 1) * n) / 2 < (int)edges.size()) {
//             cout << "error input! or n must be >" << minimumN << endl;
//             cin.clear();
//             cin.ignore(numeric_limits<streamsize>::max(), '\n');
//             continue;
//         }
//         break;
//     }
    
//     DSU dsu(n);
//     int result = sol.countComponents(n, edges);
//     cout << "[components]: " << result;

//     return 0;
// };