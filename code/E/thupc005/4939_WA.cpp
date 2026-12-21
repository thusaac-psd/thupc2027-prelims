#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
vector<array<int,2> > v;
int ls[N << 2],rs[N << 2],cnt = 0;
vector<int> tr[N<<2];
void solve(int n,int l,int r,int &p) {
    if(!p) p = ++cnt;
    if(n == 1) return;
    if(n == 2) {
        v.push_back({l,l});
        tr[p].push_back(v.size() - 1);
        return;
    }
    r--;
    int mid = (l + r) >> 1;
    v.push_back({l,mid});
    tr[p].push_back(v.size() - 1);
    v.push_back({mid + 1,r});
    tr[p].push_back(v.size() - 1);
    solve(mid - l + 1,l,mid,ls[p]);
    solve(r - mid,mid + 1,r,rs[p]);
}
string s;
int t[N];

void getans(int n,int l,int r,int p) {
    if(n == 1) {
        cout<<l<<endl;
        exit(0);
    }
    if(n == 2) {
        for(int c : tr[p]) {
            if(s[c] == '1') {
                cout<<l<<endl;
                exit(0);
            }else {
                cout<<r<<endl;
                exit(0);
            }
        }
        return;
    }
    r--;
    int mid = (l + r) >> 1;
    int o = 2;
    if(s[tr[p][0]] == '1') o = 0;
    else if(s[tr[p][1]] == '1') o = 1;
    if(o == 0) getans(mid - l + 1,l,mid,ls[p]);
    else if(o == 1) getans(r - mid,mid + 1,r,rs[p]);
    else {
        cout<<r + 1<<endl;
        exit(0);
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    int n;cin>>n;
    int p = 0;
    solve(n,1,n,p);
    cout<<v.size()<<endl;
    for(auto [l,r] : v) cout<<l<<' '<<r<<endl;
    cin>>s;
    getans(n,1,n,p);

    return 0;
}