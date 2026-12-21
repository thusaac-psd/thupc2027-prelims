#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int mod=1e9+7;
int n,a[200005],ct[65][55];
vector<int> b[65][55];
struct nd{
    int k,a,b,c;
};
struct nd1{
    int u,v;
};
void sl(){
    int S=0;
    cin>>n;
    for (int i=1;i<=n;i++){
        cin>>a[i];
        S+=a[i];
    }
    int P=0,Q=0;
    for (int i=1;i<=n;i++){
        if (S%a[i]!=0){
            cout<<"No\n";
            return ;
        }
        int x=S/a[i],p=0,q=0;
        while (x%2==0){
            x/=2;
            p++;
        }
        while (x%3==0){
            x/=3;
            q++;
        }
        if (x!=1){
            cout<<"No\n";
            return ;
        }
        b[p][q].push_back(i);
        ct[p][q]++;
        P=max(p,P);
        Q=max(q,Q);
    }
    vector<nd> op;
    for (int d=P+Q;d>=1;d--){
        int L=max(0ll,d-Q);
        int R=min(P,d);
        if (L>R) continue;
        int m=R-L+1;
        vector<pair<int,int> > cl(m);
        vector<vector<nd1> > ops(m);
        for (int i=0;i<m;i++){
            int p=L+i,q=d-p;;
            cl[i]={p,q};
            int N=b[p][q].size();
            if (!N){
                ops[i].push_back({0,0});
            }else if (p==0){
                if (N%3){
                    cout<<"No\n";
                    return ;
                }
                ops[i].push_back({0,N/3});
            }else if (q==0){
                if (N%2){
                    cout<<"No\n";
                    return ;
                }
                ops[i].push_back({N/2,0});
            }else{
                if (N<2){
                    cout<<"No\n";
                    return ;
                }
                int v0=N%2,u0=(N-v0*3)/2;
                int T=u0/3;
                vector<int> ts={0,1,T};
                sort(ts.begin(),ts.end());
                ts.erase(unique(ts.begin(),ts.end()),ts.end());
                for (int t:ts){
                    if (t<0 || t>T) continue;
                    int u=u0-t*3,v=v0+t*2;
                    ops[i].push_back({u,v});
                }
            }
        }
        vector<vector<int> > fl(m);
        for (int i=0;i<m;i++){
            fl[i].assign(ops[i].size(),1);
        }
        vector<int> ed(max(0ll,m-1),-1);
        bool cb=0;
        int Lp=max(0ll,d-1-Q),Rp=min(P,d-1);
        for (int pp=Lp;pp<=Rp;pp++){
            int qq=d-1-pp;
            if (pp==0 || qq==0) continue;
            int li=-1,ri=-1;
            if (pp>=L && pp<=R) li=pp-L;
            if (pp+1>=L && pp+1<=R){
                ri=pp-L+1;
            }
            int bs=ct[pp][qq];
            if (li==-1 && ri==-1){
                if (bs==1) cb=1;
            }else if (li!=-1 && ri==-1){
                for (int j=0;j<ops[li].size();j++){
                    if (bs+ops[li][j].v==1){
                        fl[li][j]=0;
                    }
                }
            }else if (li==-1 && ri!=-1){
                for (int j=0;j<ops[ri].size();j++){
                    if (bs+ops[ri][j].u==1){
                        fl[ri][j]=0;
                    }
                }
            }else{
                ed[li]=bs;
            }
        }
        if (cb){
            cout<<"No\n";
            return ;
        }
        vector<vector<int> > dp(m),pr(m);
        for (int i=0;i<m;i++){
            int sz=ops[i].size();
            dp[i].assign(sz,0);
            pr[i].assign(sz,-1);
            for (int j=0;j<sz;j++){
                if (!fl[i][j]) continue;
                if (i==0){
                    dp[i][j]=1;
                }else{
                    for (int k=0;k<ops[i-1].size();k++){
                        if (!dp[i-1][k]) continue;
                        bool gd=1;
                        int bs=ed[i-1];
                        if (bs!=-1){
                            int cnt=bs+ops[i-1][k].v+ops[i][j].u;
                            if (cnt==1) gd=0;
                        }
                        if (gd){
                            dp[i][j]=1;
                            pr[i][j]=k;
                            break;
                        }
                    }
                }
            }
        }
        int la=-1;
        for (int j=0;j<dp[m-1].size();j++){
            if (dp[m-1][j]){
                la=j;
                break;
            }
        }
        if (la==-1){
            cout<<"No\n";
            return ;
        }
        vector<nd1> chs(m);
        for (int i=m-1;i>=0;i--){
            chs[i]=ops[i][la];
            if (i>0){
                la=pr[i][la];
            }
        }
        for (int i=0;i<m;i++){
            int p=cl[i].first,q=cl[i].second;
            int u=chs[i].u,v=chs[i].v;
            vector<int> &vc=b[p][q];
            int pt=0;
            for (int z=0;z<u;z++){
                int x=vc[pt++],y=vc[pt++];
                op.push_back({2,x,y,0});
                b[p-1][q].push_back(min(x,y));
            }
            for (int z=0;z<v;z++){
                int x=vc[pt++],y=vc[pt++],w=vc[pt++];
                op.push_back({3,x,y,w});
                b[p][q-1].push_back(min({x,y,w}));
            }
            if (pt!=vc.size()){
                cout<<"No\n";
                return ;
            }
            vc.clear();
        }
    }
    if (b[0][0].size()!=1){
        cout<<"No\n";
        return ;
    }
    cout<<"Yes\n";
    cout<<op.size()<<"\n";
    for (auto yq:op){
        if (yq.k==2){
            if (yq.a>yq.b) swap(yq.a,yq.b);
        }else{
            if (yq.a>yq.b) swap(yq.a,yq.b);
            if (yq.b>yq.c) swap(yq.b,yq.c);
            if (yq.a>yq.b) swap(yq.a,yq.b);
        }
        cout<<yq.k<<" "<<yq.a<<" "<<yq.b<<" ";
        if (yq.k==3) cout<<yq.c;
        cout<<'\n';
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int _=1;
    cin>>_;
    while (_--){
        sl();
        for (int i=0;i<=60;i++){
            for (int j=0;j<=50;j++){
                b[i][j].clear();
                ct[i][j]=0;
            }
        }
    }
}