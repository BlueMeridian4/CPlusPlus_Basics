/*
ALGORITHM USE-CASE GUIDE — When to Use What

-------------------------------------------------------------
* SORTING ALGORITHMS
-------------------------------------------------------------
1 Bubble Sort
    ➤ Use when: Teaching, debugging, or understanding sorting basics.
    ➤ Avoid for real workloads (O(n²)).
    ➤ Simple logic; good for verifying correctness on small input.

2 Insertion Sort
    ➤ Use when: List is small or nearly sorted.
    ➤ Common in hybrid algorithms (C++ std::sort uses introsort).
    ➤ Avoid: Large, random datasets.

3 Merge Sort
    ➤ Use when: Stable sorting is needed.
    ➤ Ideal for linked lists or guaranteed O(n log n).
    ➤ Avoid: Memory-constrained systems.

4 Quick Sort
    ➤ Use when: You need fast, general-purpose sorting.
    ➤ Typically fastest due to cache locality.
    ➤ Avoid: Already sorted or adversarial data (O(n²)).

-------------------------------------------------------------
* SEARCHING ALGORITHMS
-------------------------------------------------------------
5 Linear Search
    ➤ Use when: Data is unsorted or small.
    ➤ Avoid: Large datasets.

6 Binary Search
    ➤ Use when: Data is sorted and random access is possible.
    ➤ Avoid: Unsorted data.

-------------------------------------------------------------
* GRAPH ALGORITHMS
-------------------------------------------------------------
7 BFS
    ➤ Use when: Shortest path in unweighted graph.
    ➤ Example: Levels, routing, minimum hops.

8 DFS
    ➤ Use when: Exploring components, cycles, tree traversals.

9 Dijkstra’s Algorithm
    ➤ Use when: Weighted shortest paths (no negative edges).

-------------------------------------------------------------
* DYNAMIC PROGRAMMING
-------------------------------------------------------------
10 Fibonacci Bottom-Up
    ➤ Use when: Overlapping subproblems exist.

11 Knapsack 0/1
    ➤ Use when: Optimize choice under capacity constraint.

-------------------------------------------------------------
* BACKTRACKING
-------------------------------------------------------------
12 Subsets / Permutations / Combinations
    ➤ Use when: All configurations are required.
    ➤ Avoid: n > 20 (exponential blowup).

-------------------------------------------------------------
* MISC
-------------------------------------------------------------
13 Two Sum (unordered_map)
14 Factorial / Recursion
15 Palindrome Check

-------------------------------------------------------------
* STRATEGY GUIDE
-------------------------------------------------------------
Greedy — local optimum step  
Divide & Conquer — split/merge pattern  
Dynamic Programming — overlapping subproblems  
Sliding Window — substring/subarray constraints  
Two Pointers — sorted pairs  
Union-Find — connectivity  
Recursion vs Iteration — recursion clearer, iteration faster
*/

#include <bits/stdc++.h>
using namespace std;

// =========================================================
// 🧮 BASIC SORTING ALGORITHMS
// =========================================================

// Bubble Sort
template<typename T>
vector<T> bubble_sort(vector<T> arr) {
    for (size_t i = 0; i < arr.size(); i++)
        for (size_t j = 0; j < arr.size() - i - 1; j++)
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
    return arr;
}

// Insertion Sort
template<typename T>
vector<T> insertion_sort(vector<T> arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    return arr;
}

// Merge Sort helpers
template<typename T>
vector<T> merge_vec(const vector<T>& left, const vector<T>& right) {
    vector<T> result;
    size_t i = 0, j = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] < right[j]) result.push_back(left[i++]);
        else result.push_back(right[j++]);
    }
    while (i < left.size()) result.push_back(left[i++]);
    while (j < right.size()) result.push_back(right[j++]);
    return result;
}

template<typename T>
vector<T> merge_sort(const vector<T>& arr) {
    if (arr.size() <= 1) return arr;

    size_t mid = arr.size() / 2;
    auto left = merge_sort(vector<T>(arr.begin(), arr.begin() + mid));
    auto right = merge_sort(vector<T>(arr.begin() + mid, arr.end()));
    return merge_vec(left, right);
}

// Quick Sort
template<typename T>
vector<T> quick_sort(const vector<T>& arr) {
    if (arr.size() <= 1) return arr;

    T pivot = arr[arr.size() / 2];
    vector<T> left, mid, right;

    for (auto& x : arr) {
        if (x < pivot) left.push_back(x);
        else if (x == pivot) mid.push_back(x);
        else right.push_back(x);
    }

    auto l = quick_sort(left);
    auto r = quick_sort(right);

    l.insert(l.end(), mid.begin(), mid.end());
    l.insert(l.end(), r.begin(), r.end());
    return l;
}


// =========================================================
// 🔍 SEARCHING ALGORITHMS
// =========================================================

template<typename T>
int linear_search(const vector<T>& arr, T target) {
    for (size_t i = 0; i < arr.size(); i++)
        if (arr[i] == target) return i;
    return -1;
}

template<typename T>
int binary_search_vec(const vector<T>& arr, T target) {
    int low = 0, high = arr.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}


// =========================================================
// 🔗 LINKED LIST (simple educational version)
// =========================================================

template<typename T>
struct Node {
    T data;
    Node* next;
    Node(T d) : data(d), next(nullptr) {}
};

template<typename T>
struct LinkedList {
    Node<T>* head = nullptr;

    void append(T val) {
        if (!head) {
            head = new Node<T>(val);
            return;
        }
        Node<T>* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = new Node<T>(val);
    }

    void print() const {
        Node<T>* cur = head;
        while (cur) {
            cout << cur->data << " -> ";
            cur = cur->next;
        }
        cout << "NULL\n";
    }
};


// =========================================================
// 🧭 GRAPH ALGORITHMS
// =========================================================

void bfs(const unordered_map<int, vector<int>>& graph, int start) {
    unordered_set<int> visited;
    queue<int> q;
    q.push(start);

    while (!q.empty()) {
        int node = q.front(); q.pop();
        if (visited.count(node)) continue;

        cout << node << " ";
        visited.insert(node);

        for (int neighbor : graph.at(node))
            if (!visited.count(neighbor))
                q.push(neighbor);
    }
    cout << "\n";
}

void dfs_util(const unordered_map<int, vector<int>>& graph,
              int node, unordered_set<int>& visited) {
    visited.insert(node);
    cout << node << " ";

    for (int neighbor : graph.at(node))
        if (!visited.count(neighbor))
            dfs_util(graph, neighbor, visited);
}

void dfs(const unordered_map<int, vector<int>>& graph, int start) {
    unordered_set<int> visited;
    dfs_util(graph, start, visited);
    cout << "\n";
}

// Dijkstra
unordered_map<int, double> dijkstra(
    const unordered_map<int, vector<pair<int,double>>>& graph,
    int start)
{
    unordered_map<int, double> dist;
    for (auto& [node, _] : graph) dist[node] = numeric_limits<double>::infinity();
    dist[start] = 0;

    using P = pair<double,int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, node] = pq.top(); pq.pop();
        if (d > dist[node]) continue;

        for (auto& [neighbor, w] : graph.at(node)) {
            double nd = d + w;
            if (nd < dist[neighbor]) {
                dist[neighbor] = nd;
                pq.push({nd, neighbor});
            }
        }
    }

    return dist;
}


// =========================================================
// 🧩 DYNAMIC PROGRAMMING
// =========================================================

long long fibonacci_dp(int n) {
    if (n <= 1) return n;
    vector<long long> dp(n+1);
    dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i-1] + dp[i-2];
    return dp[n];
}

// Knapsack 0/1
int knapsack(const vector<int>& wt, const vector<int>& val, int cap) {
    int n = wt.size();
    vector<vector<int>> dp(n+1, vector<int>(cap+1, 0));

    for (int i = 1; i <= n; i++)
        for (int w = 1; w <= cap; w++)
            if (wt[i-1] <= w)
                dp[i][w] = max(val[i-1] + dp[i-1][w - wt[i-1]],
                               dp[i-1][w]);
            else
                dp[i][w] = dp[i-1][w];

    return dp[n][cap];
}


// =========================================================
// 🧠 BACKTRACKING
// =========================================================

void subsets_backtrack(const vector<int>& nums, int start,
                       vector<int>& path, vector<vector<int>>& result) {
    result.push_back(path);
    for (int i = start; i < nums.size(); i++) {
        path.push_back(nums[i]);
        subsets_backtrack(nums, i + 1, path, result);
        path.pop_back();
    }
}

vector<vector<int>> subsets(const vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> path;
    subsets_backtrack(nums, 0, path, result);
    return result;
}


// =========================================================
// 🧱 UTILITIES
// =========================================================

int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n-1);
}

bool is_palindrome(const string& s) {
    return equal(s.begin(), s.begin() + s.size()/2, s.rbegin());
}

vector<int> two_sum(const vector<int>& nums, int target) {
    unordered_map<int,int> seen;
    for (int i = 0; i < nums.size(); i++) {
        int complement = target - nums[i];
        if (seen.count(complement)) return {seen[complement], i};
        seen[nums[i]] = i;
    }
    return {};
}


// =========================================================
// 🧪 SAMPLE EXECUTION
// =========================================================

int main() {
    vector<int> arr = {5,2,8,3,9};
    auto sorted = merge_sort(arr);
    for (int x : sorted) cout << x << " "; cout << endl;

    cout << "Binary Search: " << binary_search_vec(sorted, 3) << endl;

    auto ss = subsets({1,2,3});
    for (auto& s : ss) {
        for (int x : s) cout << x << " ";
        cout << endl;
    }

    unordered_map<int, vector<pair<int,double>>> g = {
        {1, {{2,1},{3,4}}},
        {2, {{1,1},{3,2},{4,5}}},
        {3, {{1,4},{2,2},{4,1}}},
        {4, {{2,5},{3,1}}}
    };

    auto dist = dijkstra(g, 1);
    for (auto& [node, d] : dist)
        cout << "Node " << node << " -> " << d << endl;

    return 0;
}
