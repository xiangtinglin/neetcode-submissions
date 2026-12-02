
// clang++ .\Test.cpp -std=c++17 -o Test.exe
// .\Test.exe

// #include <iostream>
// #include <vector>

// using namespace std;


/*
 [題目理解]
    # You are also given: an array queries where queries[j] = [uj, vj]. 
        For the jth query, you should answer whether course uj is a prerequisite of course vj or not.
    # return: boolean
        Return a boolean array answer, where answer[j] is the answer to the jth query.
    # note:
        1.The prerequisites graph has no cycles. ->> 不是找cycle
        2.小心：與 207、210 的輸入定義相反
    # thoughts:
        1.根據query設計一個查詢方法
        2.Prerequisites can also be indirect. ->> 間接擋修關係
        3.這題的核心不是「能不能修完課」，而是： 對每個查詢 [u, v]，判斷有沒有一條從 u 走到 v 的路徑。
    # Sol:
        方法	        狀態	    學到的核心
        DFS + visited	已完成	    Single-source reachability
        Floyd–Warshall	已完成	    All-pairs reachability
        Topological Sort接下來理解	按依賴順序傳遞資訊
        DFS + Hash Set	暫時跳過	DFS memoization
        DFS + Pair Memo	暫時跳過	狀態快取
*/


/*
 [一、Brute Force (DFS)]
    T:  O(V * E).
        O(V) for next.assign
        O(V + E) for traversing prerequisites then push into next(探訪V也遍歷E)
        O(m * (V + E)) total for traversing queries then call recursion dfs then push into res
    S:  O(V + E) for 不計輸出 res; 計入輸出 res：O(V+E+m)}
        O(V + E) for next after filling
        O(V) for recursion call stack(dfs)
    (where m is the number of queries, V is the number of courses, and E is the number of prerequisites.)
    
    # 最直覺的解法：每個 query 跑一次 DFS, 每次q[0]如果有any能到q[1]的path ->> true
    # thoughts:
        1. To check if course A is a prerequisite of course B, we need to determine if there is a path from A to B in the prerequisite graph. ->> tarversing
        2. 這題的 DFS 不用檢查 indegree[nei]，原因有兩個：
            (1)題目問的是「u 是否為 v 的先修課」，不是「現在能不能立刻修 v」。
            (2)題目保證整張圖沒有 cycle，所以不會有課程永遠修不了。
*/

// class Solution {
//     vector<vector<int>> next; // class member variable, class預設private(就不會被外部存取更改)
// public:
//     vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
//         // 1.container, initial: next, res
//         vector<bool> res;
//         next.assign(numCourses, vector<int> {}); // assign形同 .clear() reset; resize()只調整大小, 會保留原有的資料！ 只有「多出來的空間」會補上空的 vector<int>；如果原本的 adj[0] 裡面有數字，那些數字會被保留下來。
//         for (auto& p : prerequisites) {
//             next[p[0]].push_back(p[1]);
//         }
//         // 2.traversing each queries
//         for (auto& q : queries) {
//             // (1)call helper- dfs() & push it into res
//             res.push_back(dfs(q[0], q[1]));
//         }
//         // 3.return res;
//         return res;
//     }
// private:
//     //helper- dfs
//     bool dfs(int start, int target) { // next class member variable area ->> 就不用多穿一個參數
//         // 1.if (achieve target), return true
//         if (start == target) { // target 不變，但 start node 一直改變
//             return true;
//         }
//         // 2.recursively explore all neighbors and return true if any path reaches v.
//         for (int n : next[start]) {
//             if (dfs(n, target)) { // 一有能抵達target的path ->> 就true // target 不變，但 start node 一直改變
//                 return true;
//             }
//         }
//         // 3.Otherwise, return false
//         return false;
//     }
// };


/*
 有visited版本
*/


// class Solution {
//     vector<vector<int>> next; // class member variable, class預設private(就不會被外部存取更改)
// public:
//     vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
//         // 1.container, initial: next, res
//         vector<bool> res;
//         next.assign(numCourses, vector<int> {}); // assign形同 .clear() reset; 只調整大小（Resize）	會保留原有的資料！ 只有「多出來的空間」會補上空的 vector<int>；如果原本的 adj[0] 裡面有數字，那些數字會被保留下來。
//         for (auto& p : prerequisites) {
//             next[p[0]].push_back(p[1]);
//         }

//         // 2.traversing each queries
//         vector<bool> visited;
//         for (auto& q : queries) {
//             visited.assign(numCourses, false);  // 不同query要reset
//             // (1)call helper- dfs() & push it into res
//             res.push_back(dfs(q[0], q[1], visited));
//         }
//         // 3.return res;
//         return res;
//     }
// private:
//     //helper- dfs
//     bool dfs(int start, int target, vector<bool>& visited) { // next class member variable ->> 就不用多穿一個參數
//         // 1.if (achieve target), return true
//         if (start == target) { // target 不變，但 start node 一直改變
//             return true;
//         }
//         visited[start] = true;
//         // 2.recursively explore all neighbors and return true if any path reaches v.
//         for (int n : next[start]) {
//             if (!visited[n] && dfs(n, target, visited)) { // 一有能抵達target的path ->> 就true // target 不變，但 start node 一直改變
//                 return true;
//             }
//         }
//         // 不用撤回 visited[start] = false; ->> 這題不是在列舉「所有不同路徑」，而是在判斷： 從這個節點出發，是否能到達 target？
//         // 3.Otherwise, return false
//         return false;
//     }
// };



/*
 [二、Floyd–Warshall：預先算出所有 prerequisite 關係]
    T:  O(V^3 + V^2 + E + m). 簡化為 O(V^3 + E + m).
        O(V^2) for initializing reachable
        O(E) for traversing prerequisites
        O(V^3) for triple loop
        O(m) for traversing queries
    S:  O(V^2). 只計額外空間，不計輸出
        O(V^2) for reachable
    (where V is numCourses, E is num of prerequisites, m is num of queries)

    # thoughs:
        1.目前 DFS 的做法是：
            每來一個 query
                → 從 q[0] 重新 DFS
                → 尋找 q[1]
                ->> 時間： O(m(V+E))
            但本題：
                numCourses <= 100
                queries.length <= 10^4
                ->> 特徵是： 課程很少，但 queries 很多
            ->> 所以可以改成： 先算好任意兩門課之間是否存在路徑，之後每個 query 直接查表O(1)。
        2.關鍵container 二維 bool matrix: vector<vector<bool>> reachable
            reachable[i][j]
                代表： 課程 i 是否為課程 j 的直接或間接 prerequisite？
                也就是： 圖中是否存在 i → ... → j 的路徑？
            如何推導間接 prerequisite?
                if (reachable[i][k] && reachable[k][j]) {
                    reachable[i][j] = true;
                }
        3.  三層迴圈, 因為我們要嘗試：
            - 每一個 mid 作為中繼點
            - 每一個 s 作為起點
            - 每一個 t 作為終點
        4.middle 必須最外層，因為 Floyd–Warshall 是依照「允許哪些中繼點」分階段更新。
            早期 middle 不需要立即算出所有完整路徑；它會建立部分可達關係，提供後面的 middle 使用。
            ->> Floyd–Warshall 其實完全不是在「走圖」。
            ->> 它是在做： 每次開放一個新的轉運站 middle，然後重新檢查所有起點與終點能不能因此接通。
*/


class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        // 1.initial, container: reachable, res
        vector<vector<bool>> reachable(numCourses, vector<bool>(numCourses, false));
        vector<bool> res; // !!!不要初始化數量, 避免多出錯誤boolean ->> 後面自然會依序push_back
        // 2.traversing prerequisites fill the known reachable
        for (auto& p : prerequisites) {
            reachable[p[0]][p[1]] = true;
        }
        // 3.triple loop to find the reachable relations & assign to reachable cell
            // !!! middle 必須最外層. 迴圈順序不是「沿著路徑走的順序」，而是「動態規劃更新資料的順序」。
        for (int mid = 0; mid < numCourses; mid++) {
            for (int s = 0; s < numCourses; s++) {
                for (int t = 0; t < numCourses; t++) {
                    // 注意: 必須也要 reachable[s][t] || 避免改到正確boolean
                    reachable[s][t] = reachable[s][t] || (reachable[s][mid] && reachable[mid][t]);
                }
            }
        }
        // 4.iterate queries to look up the table reachable & push into res
        for (auto& q : queries) {
            res.push_back(reachable[q[0]][q[1]]);
        }
        // 5.return
        return res;
    }
};



// int main() {
//     Solution sol;
//     vector<vector<int>> prerequisites;
//     prerequisites = {
//         {1, 3}, {0, 2}, {1, 5}, {2, 3}
//     };
//     cout << "prerequisites list: ";
//     cout << "{";
//     string comma = "";
//     for (auto& p : prerequisites) {
//         cout << comma;
//         cout << "{";
//         cout << p[0] << ", " << p[1];
//         cout << "}";
//         comma = ", ";
//     }
//     cout << "}" << endl;

//     vector<vector<int>> queries;
//     queries = {{1, 4}, {0, 3}};
//     cout << "queries list: ";
//     cout << "{";
//     comma = "";
//     for (auto& q : queries) {
//         cout << comma;
//         cout << "{";
//         cout << q[0] << ", " << q[1];
//         cout << "}";
//         comma = ", ";
//     }
//     cout << "}" << endl;

//     int numCourses;
//     cout << "input the number of courses(>= max(the number of prerequisites)): "; cin >> numCourses;

//     vector<bool> result = sol.checkIfPrerequisite(numCourses, prerequisites, queries);
//     cout << "{";
//     comma = ""; // 注意: 不要重複宣告!!!
//     for (bool r : result) {
//         cout << comma;
//         cout << r;
//         comma = ", ";
//     }
//     cout << "}";

//     return 0;
// }