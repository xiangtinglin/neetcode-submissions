/*
 [理解題目]
    # Return the number of connected components in the graph.
    # thoughts:
        1.延續之前DSU概念算出components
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
