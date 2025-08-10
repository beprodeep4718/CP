#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
private:
    vector<int> tree;
    int n;

    void build(vector<int>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(arr, node * 2, start, mid);
            build(arr, node * 2 + 1, mid + 1, end);
            tree[node] = min(tree[node * 2], tree[node * 2 + 1]);
        }
    }

    int query(int node, int start, int end, int L, int R) {
        if (R < start || L > end) {
            return INT_MAX; // No overlap
        }
        if (L <= start && end <= R) {
            return tree[node]; // Total overlap
        }
        int mid = (start + end) / 2;
        int left_min = query(node * 2, start, mid, L, R);
        int right_min = query(node * 2 + 1, mid + 1, end, L, R);
        return min(left_min, right_min);
    }

    void update(int node, int start, int end, int idx, int value) {
        if (start == end) {
            tree[node] = value;
        } else {
            int mid = (start + end) / 2;
            if (idx <= mid) {
                update(node * 2, start, mid, idx, value);
            } else {
                update(node * 2 + 1, mid + 1, end, idx, value);
            }
            tree[node] = min(tree[node * 2], tree[node * 2 + 1]);
        }
    }

public:
    SegmentTree(vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n, INT_MAX);
        build(arr, 1, 0, n - 1);
    }

    int queryMin(int L, int R) {
        return query(1, 0, n - 1, L, R);
    }

    void updateValue(int idx, int value) {
        update(1, 0, n - 1, idx, value);
    }
};

int main() {
    vector<int> arr = {2, 5, 1, 4, 9, 3};
    SegmentTree st(arr);

    cout << st.queryMin(0, 2) << "\n"; // 1
    cout << st.queryMin(1, 4) << "\n"; // 1

    st.updateValue(2, 6); // arr[2] changes from 1 to 6
    cout << st.queryMin(0, 2) << "\n"; // 2

    return 0;
}
