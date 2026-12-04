#define ll long long int

struct Node{
    ll sum;
    ll len;
    ll wtSum;
    Node(ll sum = 0, ll len = 1, ll wtSum = 0) : sum(sum), len(len), wtSum(wtSum) {}
};

class SegmentTree {
    int n;
    vector<Node> tree;

    // Merge two children
    Node merge(Node left, Node right) {
        Node res;

        // Change this depending on the problem
        res.sum = left.sum + right.sum;      
        res.len = left.len + right.len;
        res.wtSum = 1LL * left.wtSum + 1LL * right.wtSum + 1LL * left.len * right.sum;

        return res;  
    }

    // Build tree
    void build(int node, int l, int r, vector<int>& a) {
        if (l == r) {
            tree[node] = Node(a[l], 1, a[l]);
            return;
        }

        int mid = l + (r - l) / 2;

        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);

        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // Point update: a[idx] = val
    void update(int node, int l, int r, int idx, int val) {
        if (l == r) {
            tree[node] = Node(val, 1, val);
            return;
        }

        int mid = l + (r - l) / 2;

        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);

        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // Range query: query [ql, qr]
    Node query(int node, int l, int r, int ql, int qr) {
        // Completely outside
        if (r < ql || l > qr)
            return Node(0, 0, 0);  // Identity for sum

        // Completely inside
        if (ql <= l && r <= qr)
            return tree[node];

        int mid = l + (r - l) / 2;

        if (qr <= mid) {
            return query(2 * node, l, mid, ql, qr);
        }
        if (ql > mid) {
            return query(2 * node + 1, mid + 1, r, ql, qr);
        }

        Node left = query(2 * node, l, mid, ql, qr);
        Node right = query(2 * node + 1, mid + 1, r, ql, qr);

        return merge(Node(left), Node(right));
    }

public:

    SegmentTree(vector<int>& a) {
        n = a.size();
        tree.resize(4 * n);
        build(1, 0, n - 1, a);
    }

    void update(int idx, int val) {
        update(1, 0, n - 1, idx, val);
    }

    ll query(int l, int r) {
        return query(1, 0, n - 1, l, r).wtSum;
    }
};

class Solution {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        vector<ll> ans;

        SegmentTree st(nums);

        for(auto &query : queries){
            int type = query[0];

            if(type == 1){
                int idx = query[1], val = query[2];
                st.update(idx, val);
            }

            else {
                int l = query[1], r = query[2];

                ll res = st.query(l, r);
                ans.push_back(res);
            }
        }

        return ans;

    }
};
