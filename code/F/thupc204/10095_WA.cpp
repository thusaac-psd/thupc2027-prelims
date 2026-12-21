#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int P = 998244353;
const int N = 2e6+5;
template<typename T>inline void read(T &a)
{
    a = 0;
    int f = 1;
    char c = getchar();
    while(!isdigit(c))
    {
        if(c == '-')	f = -1;
        c = getchar();
    }
    while(isdigit(c))
        a = a * 10 + c - 48,c = getchar();
    a *= f;
}

template<typename T,typename ...L> inline void read(T &a,L &...l)
{
    read(a),read(l...);
}

int n, u, v, T;
vector<int> pos[80][50];
vector<vector<int>> op;
int need[80];
ll a[N];
void doit(int x, int y, int z) {
    vector<int> a;
    for (int i = 1; i <= z; i++) {
        assert(!pos[x][y].empty());
        a.push_back(pos[x][y].back());
        pos[x][y].pop_back();
    }
    sort(a.begin(), a.end());
    op.push_back(a);
    if(z == 2) pos[x + 1][y].push_back(a[0]);
    else pos[x][y + 1].push_back(a[0]);
}
int main() {
    // freopen("a.out","r",stdin);
    // freopen("a.ans","w", stdout);
    read(T);
    while(T--) {
        read(n);
        op.clear();
        long long rem = -1;
        for (int i = 0; i < 80; i++) for (int j = 0; j < 50; j++) {
            pos[i][j].clear();
        }
        long long sum = 0;
        for (int i = 1; i <= n; i++) {
            long long tmp; int x = 0, y = 0; 
            read(tmp); sum += tmp;
            a[i] = tmp;
            //if(T == 7799) cerr<<tmp<<endl;
            while(tmp % 2 == 0) x++, tmp /= 2;
            while(tmp % 3 == 0) y++, tmp /= 3;
            //if(T == 7799) cerr<<tmp<<"_"<<endl;
            if(rem == -1) rem = tmp;
            else if(rem == -2) continue;
            else if(rem != tmp) {
                rem = -2;
            }
            pos[x][y].push_back(i);
        }
        //cerr<<sum<<' '<<rem<<endl;
        int x = 0, y = 0;
        while(sum % 2 == 0) x++, sum /= 2;
        while(sum % 3 == 0) y++, sum /= 3;
        if(sum != rem) rem = -2;
        //cerr<<sum<<' '<<rem<<endl;
        for (int i = 0; i < 80; i++) for (int j = 0; j < 50; j++) {
            if(!pos[i][j].empty() && (i > x || j > y)) rem = -2;
        }
        // printf("! %d %d\n", x, y);
        if(rem == -2) {
            printf("No\n");
        }
        else {
            int fl = 1;
            for (int j = 0; j <= y; j++) {
                need[x + 1] = 0;
                for (int i = x; i >= 0; i--) {
                    need[i] = need[i + 1] * 2;
                    if(i == x && j == y) need[i] = 1;
                    if(need[i] > n) {fl= 0; break;}
                    int cnt = pos[i][j].size();
                    if(cnt <= need[i]) need[i] -= cnt;
                    else {
                        cnt -= need[i];
                        need[i] = (3 - cnt % 3) % 3;
                    }
                    // printf("? %d %d %d\n", i, j, need[i]);
                }
                if(!fl || need[0]) {
                    fl = 0;
                    printf("No\n");
                    break;
                }
                else {
                    for(int i = 0; i <= x; i++) {
                        int nd = need[i + 1];
                        for (int t = 0; t < nd; t++) {
                            doit(i, j, 2);
                        }
                        if(i == x && j == y) continue;
                        while(!pos[i][j].empty()) doit(i, j, 3);
                    }
                }
                // printf("%d\n", fl);
            }
            if(fl) {
                // continue;
                printf("Yes\n");

                int cc = 0;
                for (auto x: op) {
                    int len = x.size();
                    printf("%d ", len);
                    cc += len - 1;
                    for (auto y: x) printf("%d ", y);
                    ll x0 = a[x[0]];
                    for(auto y:x) {
                        //cerr<<a[y]<<' '<<x0<<endl;
                        assert(a[y] == x0);
                    }
                    //cerr<<endl;
                    a[x[0]] = len * a[x[0]];
                    printf("\n");
                }
                //cerr<<cc<<' '<<n<<endl;
            }
        }
    }
}

/*
    start coding at:
    finish debugging at:
    stubid mistakes:
*/

/*
  吾日三省吾身：
  你排序了吗？
  你取模了吗？
  你用%lld输出long long 了吗？
  1LL<<x写对了吗？
  判断=0用了abs()吗？
  算组合数判了a<b吗？
  线段树build()了吗？
  .size()加了(signed)吗？
  树链剖分的DFS序是在第二次更新的吗？
  修改在询问前面吗？
  线段树合并到叶子结点return了吗？
  __builtin_ctz后面需要加ll吗？
  可撤销并查集真的要路径压缩吗？
*/
