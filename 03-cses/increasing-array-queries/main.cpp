#include <iostream>
#define in cin
#define out cout

#include <utility>
#include <vector>

using namespace std;

const int nmax = 2e5, qmax = 2e5;
int n, nrq, xx, yy, a[nmax + 2];

vector <pair <int, int>> queries[nmax + 2];
int64_t answer[qmax + 2], sp[nmax + 2];

struct elem{
    int max_elem, max_end; int64_t sum_max;
}; vector <elem> stk;

int main(){

    in.tie(NULL); out.tie(NULL);
    ios_base::sync_with_stdio(false);

    in>>n>>nrq;
    for(int i = 1; i <= n; i++){
        in>>a[i]; sp[i] = sp[i - 1] + a[i];
    }

    for(int itq = 1; itq <= nrq; itq++){
        in>>xx>>yy;
        queries[xx].push_back({yy, itq});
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

    for(int i = n; i >= 1; i--){
        elem point = elem{a[i], i, 0};
        for(; !stk.empty() && a[i] > stk.back().max_elem; ){
            point.max_end = stk.back().max_end; stk.pop_back();
        }

        point.sum_max = 1ll * point.max_elem * (point.max_end - i + 1) + (stk.empty() ? 0 : stk.back().sum_max);
        stk.push_back(point);
        
        for(auto [xx, qidx] : queries[i]){
            answer[qidx] = solve(i, xx) - (sp[xx] - sp[i - 1]);
        }
    }

    for(int itq = 1; itq <= nrq; itq++){
        out<<answer[itq]<<"\n";
    }

    return 0;
}