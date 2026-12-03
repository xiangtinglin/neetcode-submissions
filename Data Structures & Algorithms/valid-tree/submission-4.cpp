/*
 [理解題目]
    # Core:
        1. 考 valid tree 的定義, 必須同時滿足：
            (1)沒有 cycle
            (2)所有節點 connected
        2 重要性質: V 個節點，一定恰好有 V - 1 條邊
        ->> 換句話說:
            判斷 tree 的三種等價方式, 只要滿足以下任一組，就能確定是 tree：
            A. Connected + No cycle
            B. Connected + E == V - 1
            C. No cycle + E == V - 1
    # sol:
        先寫 DFS
        → 快速對照 BFS
        → 再完整學 Union-Find
*/


/*
 [1.Cycle Detection (DFS)]
    # thoughts:
        1.A graph is a valid tree if:
            It has no cycles 
            It is fully connected
        2.不是普通的有向圖 DFS，而是： 無向圖的 cycle detection。
        3.最重要的新觀念是 parent。怎麼發現需要 parent？:
            (1)原本的無向圖沒有 parent。
                parent 是 DFS 搜尋過程中，暫時產生的關係：誰呼叫我，誰就是我這次 DFS 的 parent。
            (2)無向邊： 0 — 1, 建 adjacency list 時要加入兩次：
                adj[0].push_back(1);
                adj[1].push_back(0);
                ->> 只是原路返回父節點，不是 cycle。
                    所以要跳過：
                    if (nei == parent) {
                        continue;
                    }
*/

/* 
    # 簡化版: 不用 parent, 直接檢查valid tree(E = V - 1 && connected)
        T:  O(V + E)
            O(E) for traversing edges and push
            O(V + E) for recursion dfs process
            O(V) for iterating each node to check visited or not
        S:  O(V + E).
            O(V) for visited
            O(V + E) for adj
            O(V) for worst-case recursion call stack
        (Where V is the number vertices and E is the number of edges in the graph.)

        先用 E == V-1 排除邊數不合法
              ↓
        再從 0 DFS，找出 0 所在的整個 component
              ↓
        如果所有節點都 visited，代表整張圖 connected
              ↓
        Connected + E == V-1
              ↓
        Valid Tree
*/

// class Solution {
// public:
//     bool validTree(int n, vector<vector<int>>& edges) {
//         // 1.initial
//         // 2.可直接檢查(1): E = V - 1
//         if ((int)edges.size() != (n - 1)) { // 代表非tree
//             return false;
//         }
//         // 3.檢查(2): connected ->> 建立 visited, traversing edges to build adj統計
//         vector<bool> visited(n, false);
//         vector<vector<int>> adj(n); // 記得下面指定index前, 沒先給大小 ->> error
//         for (auto& e : edges) { // undirected ->> 兩邊都要push
//             adj[e[0]].push_back(e[1]);
//             adj[e[1]].push_back(e[0]);
//         }
//         // 4.Call recursion func dfs to complete visited boolean
//         dfs(0, visited, adj); // 起點node可以是任意 ->> 若connected, 跑一次必全通
//         // 5.iterate each node to check whether visited[node] is all true(valid tree)
//         for (int i = 0; i < n; i++) {
//             if (!visited[i]) { // 只要其中一個每通 ->> 非connected
//                 return false;
//             }
//         }
//         return true;
//     }
// private:
//     void dfs(int node, vector<bool>& visited, vector<vector<int>>& adj) {
//         // 1.current node is visited
//         visited[node] = true;
//         // 2.iterate each adj[node] to find the unvisited node then call dfs(keep exploring)
//         for (int a : adj[node]) {
//             if (!visited[a]) { // visited過的不用重複做了
//                 dfs(a, visited, adj);
//             }
//         }
//     }
// };

/* 
    # 複雜版: 用 parent, 檢查valid tree(no cycle && connected)
        T:  O(V + E)
            O(E) for traversing edges and push
            O(V + E) for recursion dfs process to check no cycle
            O(V) for iterating each node to check visited or not
        S:  O(V + E).
            O(V) for visited
            O(V + E) for adj
            O(V) for worst-case recursion call stack
        (Where V is the number vertices and E is the number of edges in the graph.)

        ->> parent 版本不是單純「多記錄方向」，而是改用另一組 tree 判斷條件：
        ->> NeetCode 的 parent 版 {No Cycle} + {Connected}
        ->> parent 是為了偵測 cycle，不是為無向圖建立永久方向。
*/

class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        // 1.initial & implement: visited, adj
        vector<bool> visited(n, false);
        vector<vector<int>> adj(n);

        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        // 2.檢查 cycle: call recursion dfs to check whether has cycle & complete the visited boolean
        if (!dfs(0, -1, visited, adj)) { // 第一個沒有prev node ->> 先傳入
            return false;
        }
        // 3.檢查 connected: iterate each visited to check all connected or not
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                return false;
            }
        }
        // 4.return
        return true;
    }
private:
    // helper
    bool dfs(int node, int parent, vector<bool>& visited, vector<vector<int>>& adj) {
        // 1.label visited first then iterate each a : adj[node] to call dfs to keep checking
        visited[node] = true; // update current node
        for (auto& a : adj[node]) {
            // (1)if (a == parent) {prev direction ->> skip (not cycle & no need to deal with)}
            if (a == parent) {continue;}
            // (2)if (visited)
            if (visited[a] == true) { // 繞回已走過的 ->> cycle
                return false; 
            }
            if (!dfs(a, node, visited, adj)) { // to get here ->> a is unvisited & not prev ->> call dfs
                return false;
            }
        }
        return true;
    }
};



/*
 [二、]
    T:  O()
    S:  O()
    (where V is the number of nodes, E is the number of edges)

        # thoughts:
            1.
*/
