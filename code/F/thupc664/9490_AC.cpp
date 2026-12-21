#include<bits/stdc++.h>
#define ll long long
const int N=65;
using namespace std;
ll a[200005];
int n,s[N][N];
struct Ans{
    int x,y;
    int op;//0 左 1 上
};
vector<Ans> ans;
priority_queue<int,vector<int>,greater<int>> c[N][N];
int need[N];
bool cmp(Ans a1,Ans a2){
    if (a1.x!=a2.x) return a1.x>a2.x;
    return a1.y>a2.y;
}
void solve(){
    ans.clear();
    for (int i=0;i<=60;i++){
        for (int j=0;j<=60;j++){
            while (!c[i][j].empty()) c[i][j].pop();
            s[i][j]=0;
        }
    }
    ll sum=0;
    for (int i=1;i<=n;i++) sum+=a[i];
    for (int i=1;i<=n;i++){
        if (sum%a[i]){
            cout<<"No\n";
            return;
        }
        ll x=sum/a[i];
        int p=0,q=0;
        while (x%2==0) p++,x/=2;
        while (x%3==0) q++,x/=3;
        if (x>1){
            cout<<"No\n";
            return;
        }
        s[p][q]++;
        c[p][q].push(i);
    }
    s[0][0]=-1;
    /*for (int i=0;i<=5;i++){
        for (int j=0;j<=5;j++){
            cout<<s[i][j]<<' ';
        }
        cout<<'\n';
    }*/
    for (int i=0;i<=60;i++){
        need[61]=0;
        for (int j=60;j>=0;j--){
            need[j]=max(0,(need[j+1]+2)/3+s[i][j]);
        }
        for (int j=0;j<=60;j++){
            int t=(need[j+1]+2)/3;
            for (int k=1;k<=t;k++) ans.push_back({i,j+1,0});
            s[i][j]+=t;
            s[i][j+1]-=t*3;
        }
        if (s[i][0]>0){
            cout<<"No\n";
            return;
        }
        for (int j=0;j<=60;j++){
            for (int k=s[i][j];k<0;k++) ans.push_back({i+1,j,1});
            s[i+1][j]+=s[i][j]*2;
        }
    }
    cout<<"Yes\n";
    sort(ans.begin(),ans.end(),cmp);
    cout<<ans.size()<<'\n';
    for (Ans t:ans){
        //cout<<t.x<<' '<<t.y<<' '<<t.op<<'\n';
        if (t.op==1){
            int x=c[t.x][t.y].top();
            c[t.x][t.y].pop();
            int y=c[t.x][t.y].top();
            c[t.x][t.y].pop();
            cout<<"2 "<<x<<' '<<y<<'\n';
            c[t.x-1][t.y].push(x);
        }
        else{
            int x=c[t.x][t.y].top();
            c[t.x][t.y].pop();
            int y=c[t.x][t.y].top();
            c[t.x][t.y].pop();
            int z=c[t.x][t.y].top();
            c[t.x][t.y].pop();
            cout<<"3 "<<x<<' '<<y<<' '<<z<<'\n';
            c[t.x][t.y-1].push(x);
        }
    }
}
int main(){
    int T;
    cin>>T;
    while (T--){
        cin>>n;
        for (int i=1;i<=n;i++){
            cin>>a[i];
        }
        solve();
    }
}
