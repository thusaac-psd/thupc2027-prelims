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
	int ed[3]={0,1,2};
	for(int i=0;i<3;i++)
	{
		int wx=q[i].first-p[0].first;
		int wy=q[i].second-p[0].second;
		int wxv=wx*vy-wy*vx;
		int uxw=ux*wy-uy*wx;
		if(wxv%det!=0||uxw%det!=0)
		{
			ok=false;
			break;
		}
		int c1=wxv/det,c2=uxw/det;
		int d=((c1-c2)%3+3)%3;
		if(d!=ed[i])
		{
			ok=false;
			break;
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
