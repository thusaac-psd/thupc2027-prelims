#include<bits/stdc++.h>
using namespace std;
struct node{
    int x,y;
};
node get(long long u){
    node ans={0,0};
    while(!(u&1)){
        u>>=1; ans.x++;
    }
    while(u%3==0){
        u/=3; ans.y++;
    }
    if(u!=1){
        ans.x=ans.y=-1;
    }
    return ans;
}
node s[200005];
long long a[200005];
int tp[200005],x[200005],y[200005],z[200005],cnt;
int n;
vector<int>d[65][45];
void do2(int i,int j){
    // cerr<<"do2 "<<i<<' '<<j<<'\n';
    int u=d[i][j].back(); d[i][j].pop_back();
    int v=d[i][j].back(); d[i][j].pop_back();
    cnt++; tp[cnt]=2; x[cnt]=u; y[cnt]=v;
    d[i+1][j].push_back(u);
}
void do3(int i,int j){
    // cerr<<"do3 "<<i<<' '<<j<<'\n';
    int u=d[i][j].back(); d[i][j].pop_back();
    int v=d[i][j].back(); d[i][j].pop_back();
    int w=d[i][j].back(); d[i][j].pop_back();
    cnt++; tp[cnt]=3; x[cnt]=u; y[cnt]=v; z[cnt]=w;
    d[i][j+1].push_back(u);
}
bool build(int i,int j){
    int lk=1;
    for(int k=j-1;k>=0;k--){
        lk*=3;
        if(lk<=d[i][k].size()){
            for(int t=1;t<=lk;t+=3) do3(i,k);
            for(int t=k+1;t<j;t++){
                while(d[i][t].size()) do3(i,t);
            }
            return true;
        }else lk-=d[i][k].size();
        if(lk>n) return false;
    }
}
void solve(){
    cnt=0; for(int i=0;i<=60;i++) for(int j=0;j<=40;j++) d[i][j].clear();
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    long long tmp=a[1];
    for(int i=1;i<=n;i++) tmp=__gcd(tmp,a[i]);
    for(int i=1;i<=n;i++) a[i]/=tmp;
    for(int i=1;i<=n;i++){
        s[i]=get(a[i]);
        if(s[i].x==-1){
            cout<<"No\n"; return;
        }
    }
    long long sum=0;
    for(int i=1;i<=n;i++) sum+=a[i];
    node ed=get(sum);
    if(ed.x==-1){
        cout<<"No\n"; return;
    }
    for(int i=1;i<=n;i++){
        if(sum%a[i]!=0){
            cout<<"No\n"; return;
        }
    }
    // cerr<<"*";
    for(int i=1;i<=n;i++) d[s[i].x][s[i].y].push_back(i);
    // cerr<<ed.x<<' '<<ed.y<<'\n';
    for(int i=0;i<ed.x;i++){
        for(int j=ed.y;j>=0;j--){
            while(d[i][j].size()>=2) do2(i,j);
            if(d[i][j].size()==1){
                if(build(i,j)) do2(i,j);
                else{
                    cout<<"No\n"; return;
                }
            }
        }
    }
    for(int i=0;i<ed.y;i++){
        while(d[ed.x][i].size()) do3(ed.x,i);
    }
    cout<<"Yes\n";
    cout<<cnt<<'\n';
    for(int i=1;i<=cnt;i++){
        cout<<tp[i]<<' '<<x[i]<<' '<<y[i]; if(tp[i]==3) cout<<' '<<z[i]; cout<<'\n';
    }
    // exit(0);
}
int main(){
    // ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int t; cin>>t; while(t--) solve();
    return 0;
}