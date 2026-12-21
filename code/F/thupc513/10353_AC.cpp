#include<iostream>
#include<queue>
#define ll long long
#define endl '\n'
using namespace std;

const int MAXN=2e5+10;

ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}

struct op{
    int x,y,z;
    void out(){
        if(z==0) cout<<2<<' '<<x<<' '<<y<<endl;
        else cout<<3<<' '<<x<<' '<<y<<' '<<z<<endl;
        return;
    }
}o[MAXN];

int n,cnt;
ll a[MAXN],d,s;
priority_queue<int,vector<int>,greater<int>> q[100][100];

bool ck(ll x){
    while(x%2==0) x/=2;
    while(x%3==0) x/=3;
    return x==1;
}

void add(int id){
    ll x=a[id];
    int i=0,j=0;
    while(x%2==0) x/=2,i++;
    while(x%3==0) x/=3,j++;
    q[i][j].push(id);
    return;
}

void mian(){
    cnt=0;
    for(int i=0;i<100;i++) for(int j=0;j<100;j++) while(q[i][j].size()) q[i][j].pop();
    cin>>n;
    d=0;
    s=0;
    for(int i=1;i<=n;i++) cin>>a[i],d=gcd(d,a[i]),s+=a[i];
    for(int i=1;i<=n;i++) a[i]/=d;
    s/=d;
    for(int i=1;i<=n;i++) if(!ck(a[i])){
        cout<<"NO"<<endl;
        return;
    }
    if(!ck(s)){
        cout<<"NO"<<endl;
        return;
    }
    for(int i=1;i<=n;i++) add(i);
    int x=0,y=0;
    while(s%2==0) s/=2,x++;
    while(s%3==0) s/=3,y++;
    for(int i=0;i<x;i++){
        int nd[100]={0};
        for(int j=y;j;j--){
            if(q[i][j].size()<nd[j]) nd[j-1]=3*(nd[j]-q[i][j].size());
            else if(q[i][j].size()-nd[j]&1) nd[j-1]=3;
        } 
        for(int j=0;j<y;j++){
            if(q[i][j].size()<nd[j]){cout<<"NO"<<endl;return;}
            while(nd[j]){
                nd[j]-=3;
                int x,y,z;
                x=q[i][j].top();q[i][j].pop();
                y=q[i][j].top();q[i][j].pop();
                z=q[i][j].top();q[i][j].pop();
                o[++cnt]={x,y,z};
                q[i][j+1].push(x);
            }
        }
        for(int j=0;j<=y;j++){
            if(q[i][j].size()&1){cout<<"NO"<<endl;return;}
            while(q[i][j].size()){
                int x,y;
                x=q[i][j].top();q[i][j].pop();
                y=q[i][j].top();q[i][j].pop();
                q[i+1][j].push(x);
                o[++cnt]={x,y,0};
            }
        }
    }
    for(int i=x;i<=x;i++) for(int j=0;j<y;j++){
        while(q[i][j].size()>=3){
            int x,y,z;
            x=q[i][j].top();q[i][j].pop();
            y=q[i][j].top();q[i][j].pop();
            z=q[i][j].top();q[i][j].pop();
            o[++cnt]={x,y,z};
            q[i][j+1].push(x);
        }
    }
    if(q[x][y].size()!=1){cout<<"NO"<<endl;return;}
    cout<<"YES"<<endl;
    cout<<cnt<<endl;
    for(int i=1;i<=cnt;i++) o[i].out();
    return;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;cin>>t;while(t--) mian();
    return 0;
}
/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

*/