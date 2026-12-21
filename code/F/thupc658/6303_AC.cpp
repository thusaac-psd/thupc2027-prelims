#include<bits/stdc++.h>
using namespace std;
using ll=long long;
#define all(x) (x).begin(),(x).end()
const int N=2e5+10,M=62;
int n,n1,n2;
ll a[N];
vector<int> p[M][M];
vector<vector<int>> ans;
void op2(int i,int j){
    assert(i>0);
    assert(p[i][j].size()>=2);
    vector<int> t;
    for(;t.size()<2;){
        t.push_back(p[i][j].back());
        p[i][j].pop_back();
    }
    sort(all(t));
    ans.push_back(t);
    p[i-1][j].push_back(t[0]);
}
void op3(int i,int j){
    assert(j>0);
    assert(p[i][j].size()>=3);
    vector<int> t;
    for(;t.size()<3;){
        t.push_back(p[i][j].back());
        p[i][j].pop_back();
    }
    sort(all(t));
    ans.push_back(t);
    p[i][j-1].push_back(t[0]);
}
bool need(int i,int j){
    if(j>=n2)return 0;
    j++;
    for(;p[i][j].size()<3;){
        if(!need(i,j))return 0;
    }
    op3(i,j);
    return 1;
}
void work(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    ll sum=accumulate(a+1,a+1+n,0ll);
    ans.clear();
    for(int i=0;i<M;i++){
        for(int j=0;j<M;j++)p[i][j].clear();
    }
    n1=0,n2=0;
    for(int i=1;i<=n;i++){
        ll x=sum/a[i];
        int u=0,v=0;
        for(;x%2==0;x/=2)u++;
        for(;x%3==0;x/=3)v++;
        if(sum%a[i]||x!=1)return cout<<"No\n",void();
        p[u][v].push_back(i);
        n1=max(n1,u),n2=max(n2,v);
    }
    for(int i=n1;i>0;i--){
        for(int j=0;j<=n2;j++){
            if(p[i][j].size()%2!=0){
                if(!need(i,j))return cout<<"No\n",void();
            }
            assert(p[i][j].size()%2==0);
            for(;!p[i][j].empty();)op2(i,j);
        }
    }
    for(int j=n2;j>0;j--){
        if(p[0][j].size()%3)return cout<<"No\n",void();
        for(;!p[0][j].empty();)op3(0,j);
    }
    cout<<"Yes\n";
    cout<<ans.size()<<'\n';
    for(auto &s:ans){
        cout<<s.size();
        for(int x:s)cout<<' '<<x;
        cout<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    for(cin>>T;T--;)work();
    return 0;
}