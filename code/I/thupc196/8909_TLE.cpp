#include<bits/stdc++.h>
using namespace std;
#define int long long 
int x[7],y[7];
int fx[7],fy[7]; 
bool check()
{
	for(int i=1;i<3;i++)
	{
		if(x[i]-x[i+1]!=x[i+3]-x[i+4]||y[i]-y[i+1]!=y[i+3]-y[i+4])
		{
			return 0;
		}
	}
	//if(x[1]==x[2]) return 1;
	__int128 a=3*(x[1]-x[2]),c=3*(y[1]-y[2]),b=3*(x[1]-x[3]),d=3*(y[1]-y[3]);
	__int128 p=x[1]-x[4],q=y[1]-y[4];
	//if((a*d-b*c)==0) return ((c%__gcd(a,b))==0&&p*c==a*q);
	if((a*q-p*c)%(a*d-b*c)!=0)
	{
		return 0;
	}
	//if(a*d-b*c==0) exit(0);
	int y1=(a*q-p*c)/(a*d-b*c);
	if(a==0)
	{
		if(c==0) return 1;
		else if((q-d*y1)%c!=0) return 0;
		else return 1;
	}
	if((p-y1*b)%a!=0) return 0;
	return 1;
	
}
void make(int i)
{
	x[i]=x[1]+x[2]+x[3]-2*x[i];
	y[i]=y[1]+y[2]+y[3]-2*y[i];
}
int box[7];
bool fl=0;
void dfs(int cur)
{
	for(int i=1;i<=3;i++) x[i]=fx[i],y[i]=fy[i];
	for(int i=1;i<cur;i++)
	{
		make(box[i]);
	}
	if(check())
	{
		fl=1;
		//cout<<x[1]<<' '<<y[1]<<' '<<x[2]<<' '<<y[2]<<' '<<x[3]<<' '<<y[3]<<'\n';
		return;
	}
	if(cur>6) return;
	for(int i=1;i<=3;i++)
	{
		box[cur]=i;
		dfs(cur+1);
	}
}
signed main()
{
	//我是追逐者
	ios::sync_with_stdio(0);cin.tie(NULL);cout.tie(NULL);
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	/*x[1]=y[1]=0;
	x[2]=1,y[2]=0;
	x[3]=0,y[3]=1;
	x[4]=-3,y[4]=3;
	x[5]=-2,y[5]=3;
	x[6]=-3,y[6]=4;
	cout<<check()<<'\n';*/
	int T;
	cin>>T;
	while(T--)
	{
		for(int i=1;i<=6;i++)
		{
			cin>>fx[i]>>fy[i];
			x[i]=fx[i];
			y[i]=fy[i];
		}
		fl=0;
		dfs(1);
		if(fl)
		{
			cout<<"Yes\n";
		}
		else cout<<"No\n"; 
	}
	return 0;
}
