#include<bits/stdc++.h>
#define For(i,j,k) for(auto i=(j);i<=(k);i++)
#define dFor(i,j,k) for(auto i=(j);i>=(k);i--)
using namespace std;
#define MAXN 200005
#define MAXL 75
int n;
long long a[MAXN];
int cnt=0;
vector<int> f[MAXL][MAXL];
int s[MAXL],c[MAXL];
vector<array<int,4>> ans;
void solve(){
    cin>>n;
    long long sum=0;
    For(i,1,n){
        cin>>a[i];
        sum+=a[i];
    }
    For(i,0,70){
        For(j,0,70){
            f[i][j].clear();
        }
    }
    ans.clear();
    For(i,1,n){
        if(sum%a[i]!=0){
            cout<<"No\n";
            return ;
        }
        long long d=sum/a[i];
        int x=0,y=0;
        while(d%2==0){
            d/=2;
            x++;
        }
        while(d%3==0){
            d/=3;
            y++;
        }
        if(d!=1){
            cout<<"No\n";
            return ;
        }
        f[x][y].push_back(i);
    }
    cnt=n;
    dFor(i,70,1){
        dFor(j,70,0){
            s[j]=(s[j+1]+f[i][j].size())%2;
        }
        if(s[0]==1){
            cout<<"No\n";
            return ;
        }
        For(j,0,69){
            c[j+1]=max(s[j+1],c[j]*3-(int)f[i][j].size());
            if(c[j+1]>n/3){
                cout<<"No\n";
                return ;
            }
        }
        if(c[70]!=0){
            cout<<"No\n";
            return ;
        }
        dFor(j,70,0){
            For(p,1,c[j]){
                int x=f[i][j].back();
                f[i][j].pop_back();
                int y=f[i][j].back();
                f[i][j].pop_back();
                int z=f[i][j].back();
                f[i][j].pop_back();
                ans.push_back({3,x,y,z});
                f[i][j-1].push_back(min(min(x,y),z));
            }
        }
        For(j,0,70){
            assert(f[i][j].size()%2==0);
            if(f[i][j].size()>=2){
                For(p,0,(int)f[i][j].size()/2-1){
                    int x=f[i][j][p*2],y=f[i][j][p*2+1];
                    ans.push_back({2,x,y,-1});
                    f[i-1][j].push_back(min(x,y));
                }
            }
        }
    }
    dFor(j,70,1){
        if(f[0][j].size()%3!=0){
            cout<<"No\n";
            return ;
        }
        For(p,0,(int)f[0][j].size()/3-1){
            int x=f[0][j][p*3],y=f[0][j][p*3+1],z=f[0][j][p*3+2];
            ans.push_back({3,x,y,z});
            f[0][j-1].push_back(min(min(x,y),z));
        }
    }
    cout<<"Yes\n";
    cout<<ans.size()<<'\n';
    for(auto [d,x,y,z]:ans){
        if(d==2){
            cout<<d<<' '<<x<<' '<<y<<'\n';
        }else{
            cout<<d<<' '<<x<<' '<<y<<' '<<z<<'\n';
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}