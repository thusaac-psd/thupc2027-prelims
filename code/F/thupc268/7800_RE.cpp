#include <bits/stdc++.h>
#define int long long
#define ll long long
#define maxm 500005
#define maxn 1005
#define msk cerr
#define mod 1000000007
#define inf 0x3f3f3f3f3f3f3f3fll
using namespace std;
int T,n,m,ans=1,S;
int a[maxm],s[40][65],li[65];
vector<int>hv[40][65];
int m2[maxm],m3[maxm],t2[40][65],t3[40][65];
map<int,int>v2,v3;
struct srh{int x,y,z;};
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    {int x=1;for(int i=0;x<=1e18;i++,x=x*3)m3[i]=x,v3[x]=i;}
    cin>>T;
    while(T--){
        cin>>n;S=0;ans=1;
        for(int i=1;i<=n;i++)cin>>a[i],S+=a[i];
        memset(s,0,sizeof(s));
        memset(t2,0,sizeof(t2));
        memset(t3,0,sizeof(t3));
        for(int i=0;i<40;i++)
            for(int j=60;j>=0;j--)
                hv[i][j].clear();
        for(int i=1;i<=n;i++){
            if(S%a[i]){ans=0;break;}
            int x=S/a[i],p=__lg(x&-x);
            x>>=p;if(!v3.count(x)){ans=0;break;}
            int q=v3[x];
            // msk<<S/a[i]<<" 3^"<<q<<"*2^"<<p<<"\n";
            //这个数相当于*2^p*3^q,只有log^2个点了
            s[q][p]++;hv[q][p].push_back(i);
        }
        if(!ans){cout<<"No\n";continue;}
        // for(int i=0;i<=5;i++)for(int j=0;j<=5;j++)msk<<s[i][j]<<" \n"[j==5];
        // msk<<"s==========================\n";
        static int vis[65],sf[65],vi[65],b[65];
        for(int i=0;i<=60;i++)vis[i]=0;
        vis[0]=1;
        for(int i=0;i<40;i++){//(i,x)
            // msk<<i<<"===================\n";
            // msk<<"vis:";for(int j=0;j<=5;j++)msk<<vis[j]<<" ";msk<<"\n";
            // msk<<"s  :";for(int j=0;j<=5;j++)msk<<s[i][j]<<" ";msk<<"\n";
            // for(int j=64;j>=0;j--)sf[j]=(sf[j+1]+1)/2+s[i][j];
            // for(int j=64;j>=0;j--)vi[j]=(vi[j+1]+1)/2+vis[i];
            for(int j=0;j<=60;j++)b[j]=vis[j]-s[i][j];
            // msk<<"b  :";for(int j=0;j<=5;j++)msk<<b[j]<<" ";msk<<"\n";
            int sum=0;
            for(int j=60;j>=0;j--){
                sum=(sum+1)/2;
                t2[i][j]=sum;
                if(b[j]>0){
                    int mn=min(sum,b[j]);
                    t2[i][j]=mn;sum-=mn;b[j]-=mn;
                }
                if(b[j]<0)sum+=-b[j];
            }
            // msk<<"t2 :";for(int j=0;j<=5;j++)msk<<t2[i][j]<<" ";msk<<"\n";
            if(sum){ans=0;break;}
            for(int j=0;j<=60;j++){
                vis[j]-=t2[i][j]+s[i][j];vis[j+1]+=2*t2[i][j];
            }
            // msk<<"vis:";for(int j=0;j<=5;j++)msk<<vis[j]<<" ";msk<<"\n";
            for(int j=0;j<=60;j++)t3[i][j]=vis[j],vis[j]*=3;
        }
        for(int j=0;j<=60;j++)if(vis[j])ans=0;
        if(!ans){cout<<"No\n";continue;}
        // msk<<"?\n";
        vector<srh>A;
        for(int i=39;i>=0;i--)for(int j=60;j>=0;j--){
            if(i&&t3[i-1][j]){
                int s=t3[i-1][j];
                // msk<<"mer3:"<<i<<" "<<j<<" "<<s<<"\n";
                while(s--){
                    int x=hv[i][j].back();hv[i][j].pop_back();
                    int y=hv[i][j].back();hv[i][j].pop_back();
                    int z=hv[i][j].back();hv[i][j].pop_back();
                    if(x>y)swap(x,y);
                    if(y>z)swap(y,z);
                    if(x>y)swap(x,y);
                    // msk<<"mer:"<<x<<" "<<y<<" "<<z<<"\n";
                    A.push_back({x,y,z});hv[i-1][j].push_back(x);
                }
            }
            if(j&&t2[i][j-1]){
                int s=t2[i][j-1];
                // msk<<"mer2:"<<i<<" "<<j<<" "<<s<<"\n";
                while(s--){
                    int x=hv[i][j].back();hv[i][j].pop_back();
                    int y=hv[i][j].back();hv[i][j].pop_back();
                    if(x>y)swap(x,y);
                    // msk<<"mer:"<<x<<" "<<y<<"\n";
                    A.push_back({x,y,0});hv[i][j-1].push_back(x);
                }
            }
        }
        cout<<"Yes\n";
        cout<<A.size()<<"\n";
        for(auto [x,y,z]:A){
            if(z)cout<<3<<" "<<x<<" "<<y<<" "<<z<<"\n";
            else cout<<2<<" "<<x<<" "<<y<<"\n";
        }
    }
    return 0;
}