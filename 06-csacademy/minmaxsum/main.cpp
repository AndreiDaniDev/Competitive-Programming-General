#include <iostream>
#define in cin
#define out cout

#include <stack>

using namespace std;

const int nmax = 1e5, mod = 1e9 + 7;
int n, a[nmax + 2], pow2[nmax + 2];

int exp(int a, int b){
    if(b <= 0){ return 1; }
    int exp2 = exp(a, b >> 1);
    exp2 = 1ll * exp2 * exp2 % mod;
    return ((b & 1) ? 1ll * a * exp2 % mod : exp2);
}

int addmod(int xx, int yy){
    xx += yy;
    if(xx >= mod){
        xx -= mod;
    }
    return xx;
}

struct segmentrree{
    int tree[4 * nmax + 2];
    int lazy[4 * nmax + 2];

    void apply(int node, int vall){
        tree[node] = 1ll * tree[node] * vall % mod;
        lazy[node] = 1ll * lazy[node] * vall % mod;
    }

    void build(int node, int st, int dr){
        lazy[node] = 1;

        if(st == dr){
            tree[node] = 1;
        }else{
            int mij = (st + dr) >> 1;
            build((node << 1), st, mij);
            build((node << 1) | 1, mij + 1, dr);
            tree[node] = addmod(tree[(node << 1)], tree[(node << 1) | 1]);
        }
    }

    void propagate(int node, int st, int dr){
        if(lazy[node] != 1 && st != dr){
            apply((node << 1), lazy[node]);
            apply((node << 1) | 1, lazy[node]);
            lazy[node] = 1;   
        }
    }

    void update(int node, int st, int dr, int leftt, int rightt, int vall){
        propagate(node, st, dr);
        
        if(leftt <= st && dr <= rightt){
            apply(node, vall);
        }else{
            int mij = (st + dr) >> 1;
            if(leftt <= mij) update((node << 1), st, mij, leftt, rightt, vall);
            if(mij < rightt) update((node << 1) | 1, mij + 1, dr, leftt, rightt, vall);
            tree[node] = addmod(tree[(node << 1)], tree[(node << 1) | 1]);
        }
    }

    int query(int node, int st, int dr, int leftt, int rightt){
        propagate(node, st, dr);
        if(leftt <= st && dr <= rightt){
            return tree[node];
        }else{
            int mij = (st + dr) >> 1, qry = 0;
            if(leftt <= mij) qry += query((node << 1), st, mij, leftt, rightt);
            if(mij < rightt) qry += query((node << 1) | 1, mij + 1, dr, leftt, rightt);
            if(qry >= mod) qry -= mod;

            return qry;
        }
    }
} segtree;

int main(){

    in.tie(NULL); out.tie(NULL);
    ios_base::sync_with_stdio(false);

    in>>n; 
    for(int i = 1; i <= n; i++){
        in>>a[i];
    }

    pow2[0] = 1;
    for(int i = 1; i <= n; i++){
        pow2[i] = 2 * pow2[i - 1];
        if(pow2[i] >= mod){ pow2[i] -= mod; }
    }

    stack <int> min_stk, max_stk;
    segtree.build(1, 1, n);

    int sum_partitions = 0;
    for(int i = 1; i <= n; i++){
        segtree.update(1, 1, n, i, i, pow2[max(0, i - 2)]);

        /// min for all subsecv ///
        for(int idx; !min_stk.empty() && a[min_stk.top()] >= a[i]; ){
            idx = min_stk.top(); min_stk.pop();
            segtree.update(1, 1, n, (min_stk.empty() ? 1 : min_stk.top() + 1), idx, exp(a[idx], mod - 2));
        }
        segtree.update(1, 1, n, (min_stk.empty() ? 1 : min_stk.top() + 1), i, a[i]);

        /// max for all subsecv ///
        for(int idx; !max_stk.empty() && a[max_stk.top()] <= a[i]; ){
            idx = max_stk.top(); max_stk.pop();
            segtree.update(1, 1, n, (max_stk.empty() ? 1 : max_stk.top() + 1), idx, exp(a[idx], mod - 2));
        }
        segtree.update(1, 1, n, (max_stk.empty() ? 1 : max_stk.top() + 1), i, a[i]);

        min_stk.push(i); max_stk.push(i);

        sum_partitions = addmod(sum_partitions, 
            1ll * segtree.query(1, 1, n, 1, i) * pow2[max(0, n - i - 1)] % mod
        );
    }
    out<<sum_partitions<<"\n";

    return 0;
}