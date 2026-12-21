#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
const int mod=998244353;
const int N=4e5+5;
int n,tot,cnt;
int sz[N];
struct qwq{
    int o1,o2,o3;
}op[N];
vector<int>e[N];
map<i64,int>id;
priority_queue<i64>q;
void solve(){
    cin>>n;cnt=tot=0;
    for(i64 i=1,x;i<=n;i++){
        cin>>x;
        if(!id[x])id[x]=++tot,q.push(-x);
        sz[id[x]]++;e[id[x]].push_back(i);
    }
    int ok=1;
    while(q.size()){
        i64 u=-q.top();q.pop();
        int d=id[u];
        int x=sz[d],u2=0,u3=0;
        if(x==1){
            if(!q.size())ok=1;
            else ok=0;
            break;
        }
        u2=x%3;
        if(u2==1)u2=2;
        else if(u2==2)u2=1;
        u3=(x-2*u2)/3;
        int p=0;
        if(u2){
            if(!id[u*2])id[u*2]=++tot,q.push(-u*2);
            p=id[u*2];
            sz[p]+=u2;
            for(int i=1;i<=u2;i++){
                int a=e[d].back();e[d].pop_back();
                int b=e[d].back();e[d].pop_back();
                if(a>b)swap(a,b);
                op[++cnt]={a,b,0};
                e[p].push_back(a);
            }
        }
        if(u3){
            if(!id[u*3])id[u*3]=++tot,q.push(-u*3);
            p=id[u*3];
            sz[id[u*3]]+=u3;
            for(int i=1;i<=u3;i++){
                int a=e[d].back();e[d].pop_back();
                int b=e[d].back();e[d].pop_back();
                int c=e[d].back();e[d].pop_back();
                if(a>b)swap(a,b);
                if(b>c)swap(b,c);
                if(a>b)swap(a,b);
                op[++cnt]={a,b,c};
                e[p].push_back(a);
            }
        }
    }
    if(ok){
        cout<<"Yes"<<'\n';
        cout<<cnt<<endl;
        for(int i=1;i<=cnt;i++){
            if(op[i].o3==0)cout<<2<<' '<<op[i].o1<<' '<<op[i].o2<<'\n';
            else cout<<3<<' '<<op[i].o1<<' '<<op[i].o2<<' '<<op[i].o3<<'\n';
        }
    }else{
        cout<<"No"<<'\n';
    }
    id.clear();
    while(q.size())q.pop();
    for(int i=1;i<=tot;i++)e[i].clear(),sz[i]=0;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int _;cin>>_;
    while(_--)solve();
}