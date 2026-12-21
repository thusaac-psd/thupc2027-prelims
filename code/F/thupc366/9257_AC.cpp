#include <bits/stdc++.h>
#define ls rt<<1
#define rs rt<<1|1
#define pr pair<int,int> 
#define fi first
#define se second
#define mk make_pair
#define lb(x) (x&(-x))
#define For(i,l,r) for(int i=(l);i<=(r);i++)
#define Rep(i,r,l) for(int i=(r);i>=(l);i--)
#define ll long long
#define ull long long
#define i128 __int128
using namespace std;
const int N=2e6+3,mod=1e9+7;
const ll inf=1e18;
int _,Uid;
int n,p[64],d[64],c[64][64],c2[N],c3[N],mi[64];
ll a[N];
struct nd{
    int id,m2,m3;
};
vector<nd>ans,ct;
stack<int>v[64][64];
void init(){
    for(int i=0;(1ll<<i)<=inf;i++){
        ll w=(1ll<<i)*3;
        while(w<=inf) mi[i]++,w*=3;
    }
}void MAIN_solve(){
    cin>>n;
    memset(p,0,sizeof(p));
    For(i,0,59)
    For(j,0,mi[i]){
        c[i][j]=0;
        while(v[i][j].size()) v[i][j].pop();
    }
    a[0]=0;
    ans.clear();
    For(i,1,n){
        cin>>a[i];
        a[0]+=a[i];
    }For(i,0,n){
        c2[i]=c3[i]=0;
        while(a[i]%2==0) a[i]/=2,++c2[i];
        while(a[i]%3==0) a[i]/=3,++c3[i];
        if((i&&a[i]!=a[i-1])||c2[i]>c2[0]||c3[i]>c3[0]){
            cout<<"No\n";
            return;
        }
    }For(i,1,n)
        ++c[c2[i]][c3[i]],v[c2[i]][c3[i]].push(i);
    p[c3[0]]=1;
    Rep(i,c2[0],0){
        For(j,0,mi[i]){
            p[j]-=c[i][j],d[j]=0;
            while(p[j]<0) p[j]+=3,p[j+1]--,d[j]++;
        }
        if(p[mi[i]+1]<0){
            cout<<"No\n";
            return;
        }
        Rep(j,mi[i],0)
        For(k,1,d[j])
            ans.push_back(nd{3,i,j});
        For(j,0,mi[i]){
            For(k,1,p[j])
                ans.push_back(nd{2,i-1,j});
            p[j]<<=1;
        }
    }reverse(ans.begin(),ans.end());
    cout<<"Yes\n"<<ans.size()<<"\n";
    int A,B,C;

    for(nd i:ans){
        // cerr<<i.id<<' '<<i.m2<<" "<<i.m3<<' '<<v[i.m2][i.m3].size()<<"\n";
        
        if(i.id==2){
            A=v[i.m2][i.m3].top();v[i.m2][i.m3].pop();
            B=v[i.m2][i.m3].top();v[i.m2][i.m3].pop();
            if(A>B) swap(A,B);
            cout<<"2 "<<A<<" "<<B<<"\n";
            v[i.m2+1][i.m3].push(A);
        }else{
            A=v[i.m2][i.m3].top();v[i.m2][i.m3].pop();
            B=v[i.m2][i.m3].top();v[i.m2][i.m3].pop();
            C=v[i.m2][i.m3].top();v[i.m2][i.m3].pop();
            if(A>B) swap(A,B);
            if(A>C) swap(A,C);
            if(B>C) swap(B,C);
            cout<<"3 "<<A<<" "<<B<<" "<<C<<"\n";
            v[i.m2][i.m3+1].push(A);
        }
    }
}
signed main(){
    init();
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    _=1;
    cin>>_;
    for(Uid=1;Uid<=_;Uid++) MAIN_solve();
    return 0;
}
