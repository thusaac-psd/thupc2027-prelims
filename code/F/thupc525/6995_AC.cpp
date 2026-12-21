#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
struct msg{
    int y,bh;
    friend bool operator<(msg a,msg b){
        return a.y<b.y;
    }
};
int t,n,w[N],k,idx,dy[N],val[N];
vector<int>p[N];
vector<msg>jl[N];
bool chk(int x){
    if(x%k)return 0;
    x/=k;
    while(x%2==0)x/=2;
    while(x%3==0)x/=3;
    return x==1;
}
vector<vector<int> >rs;
void dfs(int x){
    if(p[x].size())val[x]=n;
    vector<int>jl;
    for(auto c:p[x]){
        dfs(c);
        val[x]=min(val[x],val[c]);
        jl.push_back(val[c]);
    }
    sort(jl.begin(),jl.end());
    if(jl.size())rs.push_back(jl);
}
signed main(){
    // freopen("in.txt","r",stdin);
    // freopen("out.txt","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=idx;i++)p[i].clear();
        idx=0;
        for(int i=0;i<=100;i++)jl[i].clear();
        for(int i=1;i<=n;i++){
            cin>>w[i];
            // w[i]=1e12;
        }
        k=w[1];
        while(k%2==0)k/=2;
        while(k%3==0)k/=3;
        int oks=1,he=0;
        for(int i=1;i<=n;i++){
            if(!chk(w[i]))oks=0;
            he+=w[i];
        }
        // cerr<<oks<<" "<<he<<endl;
        oks&=chk(he);
        // cerr<<oks<<endl;
        if(!oks){
            cout<<"No\n";
            continue;
        }
        for(int i=1;i<=n;i++){
            int a=0,b=0,x=w[i];
            while(x%2==0)x/=2,a++;
            while(x%3==0)x/=3,b++;
            jl[a].push_back({b,i});
        }
        int u=0,v=0;
        while(he%3==0)he/=3,u++;
        while(he%2==0)he/=2,v++;
        multiset<msg>q;
        q.insert({u,++idx});
        for(int i=v;i>=0;i--){
            // cerr<<i<<endl;
            // for(auto [c,bh]:q)cerr<<c<<" "<<bh<<endl;
            sort(jl[i].begin(),jl[i].end());
            reverse(jl[i].begin(),jl[i].end());
            for(auto [y,bh]:jl[i]){
                // cerr<<"nd"<<y<<" "<<bh<<endl;
                // for(auto [c,bh]:q)cerr<<c<<" ";
                // cerr<<endl;
                auto it=q.lower_bound({y,bh});
                if(it==q.end()){
                    oks=0;
                    break;
                }
                msg t=*it;
                q.erase(it);
                int lst=t.bh;
                for(int j=t.y-1;j>=y;j--){
                    p[lst].push_back(idx+1);
                    p[lst].push_back(idx+2);
                    p[lst].push_back(idx+3);
                    lst=idx+3;
                    q.insert({j,idx+1});
                    q.insert({j,idx+2});
                    idx+=3;
                }
                dy[bh]=lst;
                val[lst]=bh;
                if(q.size()>n){
                    oks=0;
                    break;
                }
            }
            if(!oks)break;
            multiset<msg>tmp;
            for(auto [y,bh]:q){
                p[bh].push_back(idx+1);
                p[bh].push_back(idx+2);
                tmp.insert({y,idx+1});
                tmp.insert({y,idx+2});
                idx++,idx++;
            }
            q=tmp;
            if(q.size()>n){
                oks=0;
                break;
            }
        }
        if(!oks){
            cout<<"No\n";
            continue;
        }
        rs.clear();
        dfs(1);
        cout<<"Yes\n"<<rs.size()<<"\n";
        for(auto q:rs){
            cout<<q.size()<<" ";
            for(auto c:q)cout<<c<<" ";
            cout<<"\n";
        }
    }
}