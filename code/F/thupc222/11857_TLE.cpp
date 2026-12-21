#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
#define pb push_back
#define rep(i,x,y) for(register int i=x;i<=y;i++)
#define rep1(i,x,y) for(register int i=x;i>=y;--i)
#define int long long
#define il inline
template<class T> il void in(T &x) {
    x = 0; char ch = getchar();
    int f = 1;
    while (ch < '0' || ch > '9') {if(ch=='-') f = -1; ch = getchar(); }
    while (ch >= '0' && ch <= '9') { x = (x << 3) + (x << 1) + (ch ^ 48); ch = getchar(); }
    x *= f;
}
int T=1;
const int N=2e5+10,V=63;
int ct[V][V];
int a[V][V][2];
vector<int>v[V][V];
int n,aa[N],sum;
int tx,ty;
array<int,2> nxt(int x,int y) {
    if(y+1<=ty) return {x,y+1};
    return {x+1,0};
}
int dfs(int x,int y) {
    int cnt=ct[x][y];
    if(x==tx&&y==ty) {
        return (cnt==1);
    }
    if(!cnt) {
        array<int,2>t=nxt(x,y);
        return dfs(t[0],t[1]);
    }
    if(cnt<2) return false;
    array<int,2>t=nxt(x,y);
    if(x==tx) {
        if(cnt%3) return false;
        int tt=cnt/3;
        ct[x][y]=false;
        ct[x][y+1]+=tt;
        a[x][y][1]=tt;
        if(dfs(t[0],t[1])) return 1;
        a[x][y][0]=a[x][y][1]=0;
        ct[x][y]=cnt;
        ct[x][y+1]-=tt;
    }else if(y==ty) {
        if(cnt%2) return false;
        int tt=cnt/2;
        ct[x][y]=0;
        ct[x+1][y]+=tt;
        a[x][y][0]=tt;
        if(dfs(t[0],t[1])) return 1;
        a[x][y][0]=a[x][y][1]=0;
        ct[x][y]=cnt;
        ct[x+1][y]-=tt;
    }else {
        int i=cnt%2;
        int yu=(cnt-i*3)/2;
        ct[x][y]=0;
        ct[x+1][y]+=yu;
        ct[x][y+1]+=i;
        a[x][y][0]=yu;
        a[x][y][1]=i;
        if(dfs(t[0],t[1])) return 1;
        ct[x][y]=cnt;
        ct[x+1][y]-=yu;
        ct[x][y+1]-=i;
        a[x][y][0]=0;
        a[x][y][1]=0;
        while(i<=cnt/3) {
            i+=2;
        }
        i-=2;
        if(i!=cnt%2) {
            yu=(cnt-i*3)/2;
            ct[x][y]=0;
            ct[x+1][y]+=yu;
            ct[x][y+1]+=i;
            a[x][y][0]=yu;
            a[x][y][1]=i;
            if(dfs(t[0],t[1])) return 1;
            ct[x][y]=cnt;
            ct[x+1][y]-=yu;
            ct[x][y+1]-=i;
            a[x][y][0]=0;
            a[x][y][1]=0;
        }
    }
    return false;
}
map<int,vector<int>>mp;
void solve() {
    in(n);
    sum=0;
    rep(i,1,n) in(aa[i]),sum+=aa[i];
    if(n==1) {
        puts("Yes");
        cout<<0<<endl;
        return;
    }   
    int flag=0;
    {
        rep(i,1,n) mp[aa[i]].pb(i);
        vector<array<int,4>>ans;
        while(mp.size()) {
            auto it=mp.begin();
            int val=it->first;
            vector<int>v=it->second;
            mp.erase(it);
            if(val==sum) {
                break;
            }
            int cnt=v.size();
            if(cnt<2) {
                flag=1;
                break;
            }
            int f1=(sum%(val*2)),f2=(sum%(val*3));
            if(f1&&f2) {
                flag=1;
                break;
            }
            int ct0=0,ct1=0;
            if(f1) {
                if(cnt%3) {
                flag=1;
                break;
                }else {
                    ct1=cnt/3;
                }
            }else if(f2) {
                if(cnt%2) {
                flag=1;
                break;
                }else ct0=cnt/2;
            }else {
                if(cnt%2) {
                    cnt-=3;
                    ct0=cnt/2;
                    ct1=1;
                }else {
                    ct0=cnt/2;
                }
            }
            while(ct0--) {
                int x=v.back();
                v.pop_back();
                int y=v.back();
                v.pop_back();
                ans.pb({2,x,y});
                mp[val*2].pb(min(x,y));
            }
            while(ct1--) {
                int x=v.back();
                v.pop_back();
                int y=v.back();
                v.pop_back();
                int z=v.back();
                v.pop_back();
                ans.pb({3,x,y,z});
                mp[val*3].pb(min({x,y,z}));
            }
        }
        if(!flag) {
            puts("Yes");
            for(auto to:ans) {
                if(to[0]==2) {
                    printf("%lld %lld %lld\n",to[0],to[1],to[2]);
                }else{
                    printf("%lld %lld %lld %lld\n",to[0],to[1],to[2],to[3]);
                }
            }
            return;
        }
    }
    tx=ty=0;
    int p=sum;
    while(p%2==0) {
        tx++;
        p/=2;
    }
    while(p%3==0) {
        p/=3;
        ty++;
    }
    rep(i,0,tx) rep(j,0,ty) v[i][j].clear(),ct[i][j]=0,a[i][j][0]=a[i][j][1]=false;
    rep(i,1,n) {
        int x=aa[i];
        int sx=0,sy=0;
        while(x%2==0) {
            x/=2;
            sx++;
        }
        while(x%3==0) {
            x/=3;
            sy++;
        }
        if(x!=p||sx>tx||sy>ty) {
            puts("No");
            return;
        }
        v[sx][sy].pb(i);
        ct[sx][sy]++;
    }
    if(!dfs(0,0)) {
        puts("No");
        return;
    }
    puts("Yes");
    vector<array<int,4>>ans;
    rep(y,0,ty) {
        rep(x,0,tx) {
            if(y==ty&&x==tx) continue;
            int ct0=a[x][y][0],ct1=a[x][y][1];
            auto vv=v[x][y];
            while(ct0--) {
                int x1=vv.back();
                vv.pop_back();
                int yy=vv.back();
                vv.pop_back();
                ans.pb({2,x1,yy});
                v[x+1][y].pb(min(x1,yy));
            }
            while(ct1--) {
                int aaa=vv.back();
                vv.pop_back();
                int bb=vv.back();
                vv.pop_back();
                int cc=vv.back();
                vv.pop_back();
                ans.pb({3,aaa,bb,cc});
                v[x][y+1].pb({min({aaa,bb,cc})});
            }
        }
    }
    printf("%lld\n",ans.size());
    for(auto to:ans) {
        if(to[0]==2) {
            printf("%lld %lld %lld\n",to[0],to[1],to[2]);
        }else{
            printf("%lld %lld %lld %lld\n",to[0],to[1],to[2],to[3]);
        }
    }
}
signed main() {
    in(T);
    while(T--) {
        solve();
    }
    return false;
}