#include<iostream>
#include<cstdio>
#include<vector>
#include<stack>
#include<queue>
#include<algorithm>
#define int long long
#define PII pair<int,int>
using namespace std;
int t,n,c[65][65];
PII a[200005],b[200005];
int getgcd(int a,int b){
    if(!b) return a;
    return getgcd(b,a%b);
}
int getlcm(int a,int b){
    if(!b||!a) return a+b;
    return a*b/getgcd(a,b);
}
queue<int>p[65][65];
struct node{
    int x,y,z;
};vector<node>ans;
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    cin>>t;
    while(t--){
        cin>>n;
        int gcd=0;
        ans.clear();ans.shrink_to_fit();
        for(int i=1;i<=n;i++) cin>>a[i].first,a[i].second=i,gcd=getgcd(gcd,a[i].first);
        for(int i=0;i<=60;i++){
            for(int j=0;j<=60;j++){
                c[i][j]=0;
                while(p[i][j].size()) p[i][j].pop();
            }
        }
        sort(a+1,a+n+1);
        bool suc=1;
        int mxcnt1=0,mxcnt2=0,sum=0;
        for(int i=n;i>0;i--){
            if(a[i].first%gcd){
                suc=0;
                break;
            }
            b[i].first=a[i].first/gcd;
            b[i].second=a[i].second;
            sum+=b[i].first;
            int cnt1=0,cnt2=0,u=b[i].first;
            while(u%2==0) cnt1++,u/=2;
            while(u%3==0) cnt2++,u/=3;
            if(u!=1){
                suc=0;
                break;
            }
            c[cnt1][cnt2]++;
            p[cnt1][cnt2].push(b[i].second);
        }
        int u=sum;
        while(u%2==0) mxcnt1++,u/=2;
        while(u%3==0) mxcnt2++,u/=3;
        if(u>1) suc=0;
        if(!suc){
            cout<<"No\n";
            continue;
        }
        // cout<<1<<'\n';
        for(int i=0;i<=mxcnt1;i++){
            // cout<<i<<'\n';
            if(i==mxcnt1){
                for(int j=0;j<mxcnt2;j++){
                    // cout<<i<<' '<<j<<' '<<p[i][j].size()<<'\n';
                    if(p[i][j].size()%3){
                        suc=0;break;
                    }
                    while(p[i][j].size()){
                        int x=p[i][j].front();p[i][j].pop();
                        int y=p[i][j].front();p[i][j].pop();
                        int z=p[i][j].front();p[i][j].pop();c[i][j]-=3;
                        if(x>y) swap(x,y);
                        if(x>z) swap(x,z);
                        if(y>z) swap(y,z);
                        ans.push_back({x,y,z});
                        p[i][j+1].push(x);c[i][j+1]++;
                    }
                }
                if(!suc) break;
                continue;
            }
            for(int j=mxcnt2;j>=0;j--){
                if(c[i][j]%2){
                    int nd=1;
                    stack<PII>stk;
                    for(int k=j-1;k>=0;k--){
                        nd*=3;
                        if(c[i][k]>=nd){
                            c[i][k]-=nd;
                            // cout<<i<<' '<<j<<' '<<k<<' '<<1<<'\n';
                            for(int l=1;l<=nd;l++){
                                stk.push({p[i][k].front(),k});
                                p[i][k].pop();
                            }nd=0;
                        }else{
                            nd-=c[i][k];
                            for(int l=1;l<=c[i][k];l++){
                                stk.push({p[i][k].front(),k});
                                p[i][k].pop();
                            }
                            c[i][k]=0;
                        }
                    }
                    if(nd>0){
                        suc=0;break;
                    }
                    while(stk.size()>1){
                        int val=stk.top().second;
                        queue<int>kk;
                        while(stk.size()&&stk.top().second==val) kk.push(stk.top().first),stk.pop();
                        while(kk.size()){
                            int x=kk.front();kk.pop();
                            int y=kk.front();kk.pop();
                            int z=kk.front();kk.pop();
                            if(x>y) swap(x,y);
                            if(x>z) swap(x,z);
                            if(y>z) swap(y,z);
                            ans.push_back({x,y,z});
                            stk.push({x,val+1});
                        }
                    }
                    p[i][j].push(stk.top().first);stk.pop();c[i][j]++;
                }
            }
            if(!suc) break;
            for(int j=0;j<=mxcnt2;j++){
                while(p[i][j].size()){
                    int x=p[i][j].front();p[i][j].pop();
                    int y=p[i][j].front();p[i][j].pop();c[i][j]-=2;
                    if(x>y) swap(x,y);
                    ans.push_back({x,y,0});
                    p[i+1][j].push(x);c[i+1][j]++;
                }
            }
        }
        if(!suc){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        cout<<ans.size()<<'\n';
        for(auto res:ans){
            if(res.z==0) cout<<2<<' '<<res.x<<' '<<res.y<<'\n';
            else cout<<3<<' '<<res.x<<' '<<res.y<<' '<<res.z<<'\n';
        }
    }
    return 0;
}