#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
int head[N],cnt;
long long a[N];
struct edge{
    int v,next;
}e[N<<1];
void add_edge(int u,int v){
    e[cnt]=edge{v,head[u]};
    head[u]=cnt++;
}
long long ans;
pair<long long,long long> DFS(int u,int fa){
    vector<pair<long long,int>> zheng,fu;
    for(int i=head[u];~i;i=e[i].next){
        const int v=e[i].v;
        if(v==fa) continue;
        auto P=DFS(v,u);
        zheng.push_back(make_pair(P.first,v));
        fu.push_back(make_pair(P.second,v));
    }
    sort(zheng.begin(),zheng.end());
    sort(fu.begin(),fu.end());
    if(!zheng.empty() && (int)fu.size()>=2 && zheng.back().second==fu.back().second && fu.back().first==fu[(int)fu.size()-2].first) swap(fu.back(),fu[(int)fu.size()-2]);
    if(!fu.empty() && (int)zheng.size()>=2 && zheng.back().second==fu.back().second && zheng.back().first==zheng[(int)zheng.size()-2].first) swap(zheng.back(),zheng[(int)zheng.size()-2]);
    long long num1=0,num2=0,tar1=0,tar2=0;
    if((int)zheng.size()>=2){
        a[u]+=zheng[(int)zheng.size()-2].first;
        num1+=zheng[(int)zheng.size()-2].first;
        zheng.back().first-=zheng[(int)zheng.size()-2].first;
    }
    if((int)fu.size()>=2){
        a[u]-=fu[(int)fu.size()-2].first;
        num2+=fu[(int)fu.size()-2].first;
        fu.back().first-=fu[(int)fu.size()-2].first;
    }
    if(!zheng.empty()) tar1=zheng.back().first;
    if(!fu.empty()) tar2=fu.back().first;
    if(a[u]>0){
        const long long rem=min(a[u],tar2);
        a[u]-=rem;
        tar2-=rem;
        num2+=rem;
    }else if(a[u]<0){
        const long long rem=min(-a[u],tar1);
        a[u]+=rem;
        tar1-=rem;
        num1+=rem;
    }
    if(tar1>0 && tar2>0 && zheng.back().second!=fu.back().second){
        const long long tmp=min(tar1,tar2);
        tar1-=tmp;
        tar2-=tmp;
        num1+=tmp;
        num2+=tmp;
    }
    ans+=tar1+tar2;
    num1+=max(0ll,-a[u]);
    num2+=max(0ll,a[u]);
    return make_pair(num1,num2);
}
int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
//    freopen("data.in","r",stdin);
//    freopen("H.out","w",stdout);
    int T;
    cin >> T;
    while(T--){
        int n;
        cin >> n;
        for(int i=0;i<n;++i) head[i]=-1;
        cnt=0;
        for(int i=0;i<n;++i) cin >> a[i];
        for(int i=0,u,v;i<n-1;++i){
            cin >> u >> v;
            --u;
            --v;
            add_edge(u,v);
            add_edge(v,u);
        }
        ans=0;
        auto P=DFS(0,-1);
        cout << ans+P.first+P.second << '\n';
    }
    return 0;
}