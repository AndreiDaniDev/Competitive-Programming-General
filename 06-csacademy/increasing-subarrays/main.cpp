#include <iostream>
#define in cin
#define out cout

#include <utility>
#include <vector>

using namespace std;

const int nmax = 1e6;
int n, xx, yy, a[nmax + 2];

int64_t sp[nmax + 2], max_threshold;

struct elem{
    int max_elem, max_end; int64_t sum_max;
}; vector <elem> stk;

int main(){

    in.tie(NULL); out.tie(NULL);
    ios_base::sync_with_stdio(false);

    in>>n>>max_threshold;
    for(int i = 1; i <= n; i++){
        in>>a[i]; sp[i] = sp[i - 1] + a[i];
    }

    auto solve = [&](int xx, int yy){
        int st = 0, dr = stk.size() - 1, mij, bestt = stk.size();
        stk.push_back(elem{0, xx - 1, stk.back().sum_max});

        for(; st <= dr; ){
            mij = (st + dr) >> 1;
            if(stk[mij].max_end < yy){
                bestt = mij, dr = mij - 1;
            }else{ st = mij + 1; }
        }

        int64_t sum_max = stk.back().sum_max - stk[bestt - 1].sum_max;

        xx = stk[bestt].max_end + 1;
        for(int i = bestt - 1; i >= 0 && xx <= yy; i--){
            int cnt = min(yy, stk[i].max_end) - xx + 1;
            sum_max += 1ll * stk[i].max_elem * cnt; 
            
            xx = stk[i].max_end + 1;
        }

        return sum_max;
    };

    int64_t good_secv = 0;
    for(int i = n, j = n; i >= 1; i--){
        elem point = elem{a[i], i, 0};
        for(; !stk.empty() && a[i] > stk.back().max_elem; ){
            point.max_end = stk.back().max_end; stk.pop_back();
        }

        point.sum_max = 1ll * point.max_elem * (point.max_end - i + 1) + (stk.empty() ? 0 : stk.back().sum_max);
        stk.push_back(point);
        
        for(; j >= i && solve(i, j) - (sp[j] - sp[i - 1]) > max_threshold; j--);

        good_secv += j - i + 1; 
    }

    out<<good_secv<<"\n";

    return 0;
}