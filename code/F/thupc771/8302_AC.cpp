#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define N 200005
int n;
ll a[N];
vector<int>ps[65][40];
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
pii calc(ll x){
    int c2=0,c3=0;
    while(x%2ll==0)x/=2ll,++c2;
    while(x%3ll==0)x/=3ll,++c3;
    if(x!=1)return make_pair(-1,-1);
    return make_pair(c2,c3);
}
vector<vector<int> >ret;
int cons(int x,int y,int dx,int dy){
    if(x==dx&&y==dy)return 1;
    if(x==dx){
        for(int i=y;i<dy;++i){
            int sz=(int)ps[x][i].size();
            if(sz%3!=0)return 0;
            for(int j=0;j<sz;j+=3){
                int mn=min(ps[x][i][j],min(ps[x][i][j+1],ps[x][i][j+2]));
                vector<int>s;
                s.pb(ps[x][i][j]),s.pb(ps[x][i][j+1]),s.pb(ps[x][i][j+2]);
                ret.pb(s);
                ps[x][i+1].pb(mn);
            }
            ps[x][i].clear();
        }
        return 1;
    }
    if(y==dy){
        for(int i=x;i<dx;++i){
            int sz=(int)ps[i][y].size();
            if(sz%2!=0)return 0;
            for(int j=0;j<sz;j+=2){
                int mn=min(ps[i][y][j],ps[i][y][j+1]);
                vector<int>s;
                s.pb(ps[i][y][j]),s.pb(ps[i][y][j+1]);
                ret.pb(s);
                ps[i+1][y].pb(mn);
            }
            ps[i][y].clear();
        }
        return 1;
    }
    for(int i=dy;i>y;--i){
        if(!ps[x][i].size())continue;
        int sz=ps[x][i].size();
        for(int j=0;j+1<sz;j+=2){
            int mn=min(ps[x][i][j],ps[x][i][j+1]);
            vector<int>s;
            s.pb(ps[x][i][j]),s.pb(ps[x][i][j+1]);
            ret.pb(s);
            ps[x+1][i].pb(mn);
        }
        if(sz%2==0)
            continue;
        int v=ps[x][i].back();
        ps[x][i].clear();
        ps[x][i].push_back(v);
        ll nd=3ll;
        int l=i-1;
        while(l>=y){
            if(nd>n)return 0;
            if(ps[x][l].size()>=nd)break;
            nd-=(ll)ps[x][l].size(),--l,nd*=3ll;
        }
        if(l<y)return 0;
        ll dsz=ps[x][l].size()-nd;
        while(ps[x][l].size()>dsz){
            int v=ps[x][l].back();ps[x][l].pop_back();
            int v1=ps[x][l].back();ps[x][l].pop_back();
            int v2=ps[x][l].back();ps[x][l].pop_back();
            vector<int>s;
            s.pb(v),s.pb(v1),s.pb(v2);
            ret.pb(s);
            ps[x][l+1].pb(min(v,min(v1,v2)));
        }
        ++l;
        int tt=l;
        while(l<i){
            while(ps[x][l].size()){
                int v=ps[x][l].back();ps[x][l].pop_back();
                int v1=ps[x][l].back();ps[x][l].pop_back();
                int v2=ps[x][l].back();ps[x][l].pop_back();
                vector<int>s;
                s.pb(v),s.pb(v1),s.pb(v2);
                ret.pb(s);
                ps[x][l+1].pb(min(v,min(v1,v2)));
            }
            ++l;
        }
        int mn=min(ps[x][i][0],ps[x][i][1]);
        vector<int>s;
        s.pb(ps[x][i][0]),s.pb(ps[x][i][1]);
        ret.pb(s);
        ps[x+1][i].pb(mn);
        i=tt;
    }
    for(int i=dx;i>x;--i){
        if(!ps[i][y].size())continue;
        int sz=ps[i][y].size();
        for(int j=sz%3;j<sz;j+=3){
            int mn=min(ps[i][y][j],ps[i][y][j+1]);
            mn=min(mn,ps[i][y][j+2]);
            vector<int>s;
            s.pb(ps[i][y][j]),s.pb(ps[i][y][j+1]);
            s.pb(ps[i][y][j+2]);
            ret.pb(s);
            ps[i][y+1].pb(mn);
        }
        if(sz%3==0)
            continue;
        while(ps[i][y].size()>sz%3)
            ps[i][y].pop_back();
        ll nd=3-sz%3;
        nd*=2ll;
        int l=i-1;
        while(l>=x){
            if(nd>n)return 0;
            if(ps[l][y].size()>=nd)break;
            nd-=ps[l][y].size(),--l,nd*=2ll;
        }
        if(l<x)return 0;
        ll dsz=ps[l][y].size()-nd;
        while(ps[l][y].size()>dsz){
            int v=ps[l][y].back();ps[l][y].pop_back();
            int v1=ps[l][y].back();ps[l][y].pop_back();
            vector<int>s;
            s.pb(v),s.pb(v1);
            ret.pb(s);
            ps[l+1][y].pb(min(v,v1));
        }
        ++l;
        int tt=l;
        while(l<i){
            while(ps[l][y].size()){
                int v=ps[l][y].back();ps[l][y].pop_back();
                int v1=ps[l][y].back();ps[l][y].pop_back();
                vector<int>s;
                s.pb(v),s.pb(v1);
                ret.pb(s);
                ps[l+1][y].pb(min(v,v1));
            }
            ++l;
        }
        int mn=min(ps[i][y][0],min(ps[i][y][1],ps[i][y][2]));
        vector<int>s;
        s.pb(ps[i][y][0]),s.pb(ps[i][y][1]);
        s.pb(ps[i][y][2]);
        ret.pb(s);
        ps[i][y+1].pb(mn);
        i=tt;
    }
    if(ps[x][y].size()%6!=0)
        return 0;
    for(int i=0;i<ps[x][y].size();i+=6){
        int v=min(ps[x][y][i],ps[x][y][i+1]);
        vector<int>s;s.resize(2);
        s[0]=ps[x][y][i],s[1]=ps[x][y][i+1];
        ret.pb(s);
        int v1=min(ps[x][y][i+2],ps[x][y][i+3]);
        s[0]=ps[x][y][i+2],s[1]=ps[x][y][i+3];
        ret.pb(s);
        int v2=min(ps[x][y][i+4],ps[x][y][i+5]);
        s[0]=ps[x][y][i+4],s[1]=ps[x][y][i+5];
        ret.pb(s);
        s.resize(3);
        s[0]=v,s[1]=v1,s[2]=v2;
        ret.pb(s);
        ps[x+1][y+1].pb(min(min(v,v1),v2));
    }
    ps[x][y].clear();
    return cons(x+1,y+1,dx,dy);
}
ll gcd1(ll x,ll y){
    if(!y)return x;
    return gcd1(y,x%y);
}
void slv(){
    ret.clear();
    scanf("%d",&n);
    for(int i=0;i<=60;++i)
        for(int j=0;j<40;++j)
            ps[i][j].clear();
    int fl=1;
    ll s=0;
    for(int i=1;i<=n;++i)
        scanf("%lld",&a[i]);
    ll g=a[1];
    for(int i=2;i<=n;++i)
        g=gcd1(g,a[i]);
    for(int i=1;i<=n;++i)
        a[i]/=g;
    for(int i=1;i<=n;++i){
        pii v=calc(a[i]);
        if(v.fi==-1)fl=0;
        else ps[v.fi][v.se].pb(i);
        s+=a[i];
    }
    pii v=calc(s);
    if(v.fi==-1||fl==0){
        puts("No");
        return;
    }
    if(!cons(0,0,v.fi,v.se))
        puts("No");
    else{
        puts("Yes");
        printf("%d\n",ret.size());
        for(auto v:ret){
            printf("%d ",v.size());
            sort(v.begin(),v.end());
            for(auto v1:v)
                printf("%d ",v1);
            puts("");
        }
    }
}
int main(){
    int t;cin>>t;
    while(t--)slv();
    return 0;
}