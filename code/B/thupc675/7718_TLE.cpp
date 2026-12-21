#include<bits/stdc++.h>
using namespace std;
struct node{
    int to,fl,dp;
};
constexpr int END =1<<30,dm= END -1;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,ml=INT_MAX;
    cin>>n;
    vector<string> s(n);
    for(auto &x :s) cin>>x,
    ml=min(ml,(int)x.size());
    sort(s.begin(),s.end());
    s.erase(unique(s.begin(),s.end()),s.end());
    if((n=s.size())==1) return cout<<s[0].size()<<endl,0;
    int ss=accumulate(s.begin(),s.end(),0,[](int a,auto &b){return a+(int)b.size();});
    vector<node> ns;
    vector<array<int,26> > tr;
    vector<int> bh,stk;
    vector<pair<int,string_view> > act;
    auto solve=[&](int lt) -> int{
        if(!lt) return 0;
        ns.assign(ss+2,{});
        tr.assign(2,{});
        tr.reserve(n+1);
        ns[1].to=-1;
        int vv=1,st=0,rd=0;
        act.clear();
        for(auto &x :s) act.emplace_back(1,x);
        while(!act.empty()){
            int w=0;
            for(auto [u,sv] : act){
                if(sv.empty()){
                    ns[u].dp = END;
                    if(sv.data()==s[0].data()+s[0].size()) st=u;
                    continue;
                    }
                    int c=sv[0]-'a',&t=ns[u].to;
                    if(t>0&&(t&31)!=c) tr.emplace_back()[t&31]=t>>5,t=-(int)tr.size()+1;
                    if(!t) t=(++vv<<5)|c;
                    act[w++]={t>0?t>>5:(tr[-t][c]?tr[-t][c]:tr[-t][c]=++vv),sv.substr(1)};
                }
            act.resize(w);
        }
        auto go=[&](int u,int c){
            int t=ns[u].to;
            return !t?0:t>0?((t&31)==c?(t>>5):0):tr[-t][c];
        };
        for(int u=1;u<=vv;u++){
            int t=ns[u].to,nd=(ns[u].dp&dm)+1,fu=ns[u].fl;
            auto push=[&](int c,int v){
                int f=fu,g=0;
                while(f>1&&!(g=go(f,c))) f=ns[f].fl;
                if(!g&&f) g=tr[1][c];
                ns[v].fl=g?g:1;
                ns[v].dp |=nd;
            };
            if(t>0) push(t&31,t>>5);
            else for(int c=0;t<0&&c<26;c++) if(tr[-t][c]) push(c,tr[-t][c]);
        }
        for(int u=vv;u>=1;u--) if(int t=ns[u].to;t>0){
            int v=t>>5;
            ns[u].to=((ns[v].dp&END)||ns[v].to<0)?v:ns[v].to;
        }
        bh.assign(lt+1,0);
        auto rh=[&](int x,int d){
            if(!(ns[x].dp&END)) return 0;
            ns[x].dp^=END;
            if(++rd==n) return 1;
            for(;x>1&&ns[x].fl>0;) x=exchange(ns[x].fl,-exchange(bh[min(ns[x].dp&dm,d)],x));
            return 0;
        };
        rh(st,lt);
        for(int d=lt;d>=1;d--) while(int r=exchange(bh[d],bh[d]?-ns[bh[d]].fl:0)){
            stk.assign(1,r);
            while(!stk.empty()){
                int u=stk.back();stk.pop_back();
                for(int t;u;u=t>0?t:0){
                    if(rh(u,d)) return d;
                    if((t=exchange(ns[u].to,0))<0) for(int v: tr[-t]) if(v) stk.push_back(v);
                }
            }
        }
        return 0;
    };
    int ans=solve(ml);
    if(ans){
        for(auto &x :s) reverse(x.begin(),x.end());
        ans=solve(ans);
    }
    printf("%d\n",ans);
}