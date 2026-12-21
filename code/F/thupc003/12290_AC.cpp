#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<vector>
#include<map>
#include<set>
#include<queue>
using namespace std;
typedef long long ll;
typedef long double ld;
const int N=2e5+10;
int n,A,B;
ll a[N],S[70][50],F[70][50],G[70][50],p2[70],p3[50];
vector<int>id[70][50];
struct node
{
    int d,x,y,z;
};
int main()
{
    int T;scanf("%d",&T);
    while(T--)
    {
        scanf("%d",&n);
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]);

        ll aim=0;
        for(int i=1;i<=n;i++) aim+=a[i];
        ll tmp=aim;A=0,B=0;
        while(tmp%2==0) A++,tmp/=2;
        while(tmp%3==0) B++,tmp/=3;
        aim/=tmp;

        p2[0]=p3[0]=1;
        for(int i=1;i<=A+1;i++) p2[i]=2ll*p2[i-1];
        for(int i=1;i<=B+1;i++) p3[i]=3ll*p3[i-1];

        for(int i=0;i<=A;i++)
            for(int j=0;j<=B;j++) id[i][j].clear(),S[i][j]=F[i][j]=G[i][j]=0;
        bool check=1;
        for(int i=1;i<=n;i++)
        {
            if(a[i]%tmp!=0) check=0;
            else
            {
                ll x=a[i]/tmp;
                int k1=0,k2=0;
                while(x%2==0) k1++,x/=2;
                while(x%3==0) k2++,x/=3;
                if(x!=1||k1>A||k2>B) check=0;
                id[k1][k2].push_back(i);
                S[k1][k2]+=a[i]/tmp;
            }
        }
        if(!check)
        {
            printf("No\n");
            continue;
        }

        for(int i=0;i<=A;i++)
            for(int j=0;j<=B;j++)
            {
                if(i>0) S[i][j]+=S[i-1][j];
                if(j>0) S[i][j]+=S[i][j-1];
                if(i>0&&j>0) S[i][j]-=S[i-1][j-1];
            }
        S[A][B]-=aim;

        for(int i=A;i>=0;i--)
            for(int j=0;j<=B;j++)
            {
                ll w=p2[i]*p3[j],x=(j>0?F[i][j-1]:0);
                ll lim=x;
                if(i<A) lim=max(lim,F[i+1][j]+S[i][j]-S[i+1][j]);
                ll y=0;
                if(i==A) y=0;
                else if(j==B) y=S[i][j];
                else
                {
                    y=x+((lim-x+2ll*w-1)/(2ll*w))*2ll*w;
                    while((S[i][j]-y)%p3[j+1]!=0)
                    {
                        y+=2ll*w;
                        // printf("y=%lld\n",y);
                    }
                }
                if(y<lim||y>S[i][j]||(y-x)%(2ll*w)!=0||(S[i][j]-y)%p3[j+1]!=0) check=0;
                F[i][j]=y;
            }
        if(!check)
        {
            printf("No\n");
            continue;
        }
        printf("Yes\n");
        for(int i=0;i<=A;i++)
            for(int j=0;j<=B;j++) G[i][j]=S[i][j]-F[i][j];
        vector<node>ans;ans.clear();
        for(int i=0;i<=A;i++)
            for(int j=0;j<=B;j++)
            {
                ll w=p2[i]*p3[j];
                ll F1=(j>0?F[i][j-1]:0),G1=(i>0?G[i-1][j]:0);
                ll x=(F[i][j]-F1)/(2ll*w),y=(G[i][j]-G1)/(3ll*w);
                while(x--)
                {
                    int a=id[i][j].back();id[i][j].pop_back();
                    int b=id[i][j].back();id[i][j].pop_back();
                    ans.push_back({2,a,b,0});
                    id[i+1][j].push_back(min(a,b));
                }
                while(y--)
                {
                    int a=id[i][j].back();id[i][j].pop_back();
                    int b=id[i][j].back();id[i][j].pop_back();
                    int c=id[i][j].back();id[i][j].pop_back();
                    ans.push_back({3,a,b,c});
                    id[i][j+1].push_back(min(a,min(b,c)));
                }
            }
        printf("%d\n",ans.size());
        for(int i=0;i<ans.size();i++)
        {
            if(ans[i].d==2) printf("%d %d %d\n",ans[i].d,ans[i].x,ans[i].y);
            else printf("%d %d %d %d\n",ans[i].d,ans[i].x,ans[i].y,ans[i].z);
        }
    }
    return 0;
}