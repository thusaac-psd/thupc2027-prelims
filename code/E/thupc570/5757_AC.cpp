#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,mod=998244353;
typedef long long ll;
typedef pair<ll,ll> PII;
typedef array<ll,2> a2;
typedef array<ll,3> a3;
ll n,m,k;
ll a[N];

vector<a2> ans;

vector<a2> now;

typedef struct{
    int l,r;
}Node;

Node tr[N];


int sum[N];

int LG[N];


void build(int u,int l,int r){
    // cout<<u<<" "<<l<<" "<<r<<endl;
    tr[u]={l,r};
    if(l==r){
        return;
    }else{
        if((1<<LG[r-l+1])==r-l+1){
            
            int mid=l+r>>1;
            build(u<<1,l,mid);
            build(u<<1|1,mid+1,r);
        }else{
            int tmp=1<<LG[r-l+1];
            int mid=l+tmp-1;
            build(u<<1,l,mid);
            build(u<<1|1,mid+1,r);
        }
    }
}


void __(){
    cin>>n;
    build(1,1,n);
    ans.push_back({tr[2].l,tr[2].r});
    for(int i=5;i+4<N;i+=4){
        if(tr[i].l==0&&tr[i+1].l==0){
            continue;
        }else if(tr[i].l==0){
            ans.push_back({tr[i+1].l,tr[i+1].r});
        }else if(tr[i+1].l==0){
            ans.push_back({tr[i].l,tr[i].r});
        }else ans.push_back({tr[i].l,tr[i+1].r});
    }
    cout<<ans.size()<<endl;
    for(auto [l,r]:ans) cout<<l<<" "<<r<<endl;
    string s;
    cin>>s;
    for(int i=0;i<s.size();i++){
        int t=s[i]-'0';
        int l=ans[i][0],r=ans[i][1];
        if(t==0){
            sum[1]++;
            sum[l]--;
            sum[r+1]++;
        }else{
            sum[l]++;
            sum[r+1]--;
        }
    }
    for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
    for(int i=1;i<=n;i++){
        if(ans.size()==sum[i]){
            cout<<i<<endl;
            return;
        }
    }
    
}


int main(){
    for(int i=2;i<N;i++) LG[i]=LG[i/2]+1;
    ios::sync_with_stdio(0);
    cin.tie(0);
    int _=1;
    // cin>>_;
    while(_--){
        __();
    }
}
