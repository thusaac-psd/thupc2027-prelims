#include<bits/stdc++.h>
#define int __int128
using namespace std;
namespace fastIO
{
    int in()
    {
        int k=0,f=1;
        char c=getchar();
        while(c<'0'||c>'9')
        {
            if(c=='-')f=-1;
            c=getchar();
        }
        while(c>='0'&&c<='9')k=k*10+c-'0',c=getchar();
        return k*f;
    }
    void out(int x)
    {
        if(x<0)putchar('-'),x=-x;
        if(x<10)putchar(x+'0');
        else out(x/10),putchar(x%10+'0');
    }
    void fast()
    {
	    ios::sync_with_stdio(false);
	    cin.tie(0);
	    cout.tie(0);
    }
    void input()
    {
	    freopen(".in","r",stdin);
	    freopen(".out","w",stdout);
    }
};
using namespace fastIO;
#define pii pair<int,int>
int dis(pii a,pii b)
{
	return (a.first-b.first)*(a.first-b.first)+(a.second-b.second)*(a.second-b.second);
}
pii p[3],q[3];
void solve()
{
	for(int i=0;i<3;i++)p[i].first=in(),p[i].second=in();
	for(int i=0;i<3;i++)q[i].first=in(),q[i].second=in();
	vector<int> dp={dis(p[0],p[1]),dis(p[1],p[2]),dis(p[2],p[0])};
	vector<int> dq={dis(q[0],q[1]),dis(q[1],q[2]),dis(q[2],q[0])};
	sort(dp.begin(),dp.end());
	sort(dq.begin(),dq.end());
	if(dp!=dq)
	{
		cout<<"No\n";
		return;
	}
	int ux=p[1].first-p[0].first,uy=p[1].second-p[0].second,vx=p[2].first-p[0].first,vy=p[2].second-p[0].second;
	int det=ux*vy-uy*vx;
	int wx=(q[0].first-p[0].first);
	int wy=(q[0].second-p[0].second);
	int wxv=wx*vy-wy*vx;
	int uxw=ux*wy-uy*wx;
	bool ok=true;
	if(wxv%det!=0)ok=false;
	if(uxw%det!=0)ok=false;
	if(ok)
	{
		int ansx=wxv/det;
		int ansy=uxw/det;
		if(abs((long long)(ansx-ansy))%3!=0)ok=false;
		if(ansx==0&&ansy==0)
		{
			int aqx=q[1].first-q[0].first,aqy=q[1].second-q[0].second;
			int bqx=q[2].first-q[0].first,bqy=q[2].second-q[0].second;
			int m11=(aqx*vy-bqx*uy)/det;
			int m12=(-aqx*vx+bqx*ux)/det;
			int m21=(aqy*vy-bqy*uy)/det;
			int m22=(-aqy*vx+bqy*ux)/det;
			int mod11=(m11%3+3)%3,mod12=(m12%3+3)%3;
			int mod21=(m21%3+3)%3,mod22=(m22%3+3)%3;
			bool ans=false;
			if(mod11==1&&mod12==0&&mod21==0&&mod22==1)ans=true;
			if(mod11==2&&mod12==1&&mod21==0&&mod22==1)ans=true;
			if(mod11==1&&mod12==0&&mod21==1&&mod22==2)ans=true;
			if(mod11==0&&mod12==2&&mod21==1&&mod22==2)ans=true;
			if(mod11==2&&mod12==1&&mod21==2&&mod22==0)ans=true;
			if(mod11==0&&mod12==2&&mod21==2&&mod22==0)ans=true;
			if(!ans)ok=false;
		}
	}
	cout<<(ok?"Yes\n":"No\n");
}
signed main()
{

	int T=in();
	while(T--)
	{
		solve();
	}
	return 0;
}
