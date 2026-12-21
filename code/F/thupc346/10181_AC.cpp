#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+5;
long long mi_2[65],mi_3[45];//60 38
int n;
long long a[maxn],sum;
struct QQ{
    int x,y;//x:2 y:3
}qq[maxn];
vector<int> tu[65][45];
long long cnt_live[65][45];
long long opt_xia[65][45],opt_zuo[65][45];
struct ANS{
    int d,x,y,z;
}ans[maxn];int tot;
void solve()
{
    // init...
    tot=0;
    for (int i=0;i<=60;i++)
        for (int j=0;j<=38;j++)
            tu[i][j].clear(),
            cnt_live[i][j]=opt_xia[i][j]=opt_zuo[i][j]=0;


    scanf("%d",&n);sum=0;
    for (int i=1;i<=n;i++)  scanf("%lld",&a[i]),sum+=a[i];
    for (int i=1;i<=n;i++)
    {
        if (sum%a[i])   {printf("No\n");return ;}
        qq[i].x=qq[i].y=0;
        long long tmp=sum/a[i];
        for (;tmp%2==0;qq[i].x++)  tmp/=2;
        for (;tmp%3==0;qq[i].y++)  tmp/=3;
        if (tmp!=1)    {printf("No\n");return ;}
        tu[qq[i].x][qq[i].y].push_back(i);
    }

    for (int i=0;i<=60;i++)
        for (int j=0;j<=38;j++)
            cnt_live[i][j]=((int)tu[i][j].size());
    cnt_live[0][0]=-1;

    for (int i=0;i<=60;i++)
    {
        for (int j=38;j>=0;j--)
        {
            cnt_live[i][j]+=opt_zuo[i][j+1];//??
            if (cnt_live[i][j]<=0)  continue;
            if (j==0)   {printf("No\n");return ;}
            opt_zuo[i][j]=(cnt_live[i][j]+2)/3;//shang qu zheng
            cnt_live[i][j]=-opt_zuo[i][j]*3+cnt_live[i][j];
        }
        for (int j=0;j<=38;j++)
        {
            cnt_live[i+1][j]+=cnt_live[i][j]*2;
            opt_xia[i+1][j]=-cnt_live[i][j];
        }
    }

    for (int i=60;i>=0;i--)
        for (int j=38;j>=0;j--)
        {
            for (int e=1;e<=opt_xia[i][j];e++)
            {
                tot++;ans[tot].d=2;
                ans[tot].x=tu[i][j].back();tu[i][j].pop_back();
                ans[tot].y=tu[i][j].back();tu[i][j].pop_back();
                tu[i-1][j].push_back(min(ans[tot].x,ans[tot].y));
            }
            for (int e=1;e<=opt_zuo[i][j];e++)
            {
                tot++;ans[tot].d=3;
                ans[tot].x=tu[i][j].back();tu[i][j].pop_back();
                ans[tot].y=tu[i][j].back();tu[i][j].pop_back();
                ans[tot].z=tu[i][j].back();tu[i][j].pop_back();
                tu[i][j-1].push_back(min(ans[tot].x,min(ans[tot].y,ans[tot].z)));
            }
        }
    
    printf("Yes\n");
    printf("%d\n",tot);
    for (int i=1;i<=tot;i++)
    {
        printf("%d ",ans[i].d);
        if (ans[i].d==2)  printf("%d %d\n",ans[i].x,ans[i].y);
        else              printf("%d %d %d\n",ans[i].x,ans[i].y,ans[i].z);
    }
}
int main()
{
    // freopen("in.in","r",stdin);
    // freopen("out.out","w",stdout);
    mi_2[0]=mi_3[0]=1;
    for (int i=1;i<=60;i++) mi_2[i]=mi_2[i-1]*2;
    for (int i=1;i<=38;i++) mi_3[i]=mi_3[i-1]*3;
    int T;scanf("%d",&T);
    while (T--) solve();
    return 0;
}