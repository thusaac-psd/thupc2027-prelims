#include<bits/stdc++.h>
#define int __int128
using namespace std;
const int N=2000005;
int head[N],cnt;
int a[N];
struct edge{
    int v,next;
}e[N<<1];
void add_edge(int u,int v){
    e[cnt]=edge{v,head[u]};
    head[u]=cnt++;
}
int ans;
pair<int,int> DFS(int u,int fa){
    vector<int> zheng,fu;
    for(int i=head[u];~i;i=e[i].next){
        const int v=e[i].v;
        if(v==fa) continue;
        auto P=DFS(v,u);
        zheng.push_back(P.first);
        fu.push_back(P.second);
    }
    sort(zheng.begin(),zheng.end());
    sort(fu.begin(),fu.end());
    int num1=0,num2=0,tar1=0,tar2=0;
    if((int)zheng.size()>=2){
        a[u]+=zheng[(int)zheng.size()-2];
        num1+=zheng[(int)zheng.size()-2];
        zheng.back()-=zheng[(int)zheng.size()-2];
    }
    if((int)fu.size()>=2){
        a[u]-=fu[(int)fu.size()-2];
        num2+=fu[(int)fu.size()-2];
        fu.back()-=fu[(int)fu.size()-2];
    }
    if(!zheng.empty()) tar1=zheng.back();
    if(!fu.empty()) tar2=fu.back();
    if(a[u]>0){
        const int rem=min(a[u],tar2);
        a[u]-=rem;
        tar2-=rem;
        num2+=rem;
    }else if(a[u]<0){
        const int rem=min(-a[u],tar1);
        a[u]+=rem;
        tar1-=rem;
        num1+=rem;
    }
    const int tmp=min(tar1,tar2);
    tar1-=tmp;
    tar2-=tmp;
    num1+=tmp;
    num2+=tmp;
    ans+=tar1+tar2;
    num1+=max((int)0,-a[u]);
    num2+=max((int)0,a[u]);
    return make_pair(num1,num2);
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    // freopen("data.in","r",stdin);
    // freopen("H.out","w",stdout);
    long long T;
    cin >> T;
    while(T--){
        long long n;
        cin >> n;
        for(int i=0;i<n;++i) head[i]=-1;
        cnt=0;
        for(int i=0;i<n;++i){
            long long x;cin>>x;
            a[i]=x;
        }
        for(long long i=0,u,v;i<n-1;++i){
            cin >> u >> v;
            --u;
            --v;
            add_edge(u,v);
            add_edge(v,u);
        }
        ans=0;
        auto P=DFS(0,-1);
        cout << (long long)(ans+P.first+P.second) << '\n';
    }
    return 0;
}