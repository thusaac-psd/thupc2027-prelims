#include<bits/stdc++.h>
#define sz(x) ((int)x.size())
#define pb push_back
#define mpr make_pair
#define fr first
#define sc second
#define LL long long
#define mem(x) memset((x),0,sizeof((x)))
#define int long long
using namespace std;
const int N=2e5+5,LGV=68;
int n;
LL a[N],gc;
LL gcd(LL a,LL b)
{
	return b?gcd(b,a%b):a;
}
struct aans{
	int k,a,b,c;
};
vector <aans> ans;
vector <int> num[LGV][LGV];
int find(int i,int j)
{
	if(i<0 || j<0) return -1;
	if(num[i][j].size())
	{
		int x=num[i][j].back();
		num[i][j].pop_back();
		return x;
	}
	int p[4];
	for(int t=1;t<=3;t++)
	{
		int x=find(i,j-1);
		p[t]=x;
		if(p[t]==-1) return -1;
	}
	sort(p+1,p+4);
	ans.pb((aans){3,p[1],p[2],p[3]});
	return p[1];
}
void solve()
{
	ans.clear();
	for(int i=0;i<=64;i++)
	{
		for(int j=0;j<=40;j++) num[i][j].clear();
	}
	gc=0;
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i],gc=gcd(gc,a[i]);
	LL s=0;
	for(int i=1;i<=n;i++)
	{
		a[i]/=gc;
		s+=a[i];
		LL x=a[i];
		int c2=0,c3=0;
		while(x && x%2==0) x/=2,c2++;
		while(x && x%3==0) x/=3,c3++;
		if(x>1)
		{
			cout<<"No\n";
			return ;
		}
		num[c2][c3].pb(i);
	}
	int cnt2=0,cnt3=0;
	LL x=s;
	while(x && x%2==0) cnt2++,x/=2;
	while(x && x%3==0) cnt3++,x/=3;
	if(x>1)
	{
		cout<<"No\n";
		return ;
	}
//	cerr<<cnt2<<" "<<cnt3<<"\n";
//	cout<<"AAA\n";
	for(int x=0;x<cnt2;x++)
	{
		for(int y=cnt3;y>=0;y--)
		{
//			cerr<<x<<" "<<y<<" "<<num[x][y].size()<<"\n"; 
			while(num[x][y].size())
			{
				int aa=find(x,y),bb=find(x,y);
				if(aa==-1 || bb==-1)
				{
					cout<<"No\n";
					return ;
				}
//				cerr<<"c"<<aa<<" "<<bb<<"\n";
				if(aa>bb) swap(aa,bb);
				ans.pb((aans){2,aa,bb,0});
				num[x+1][y].pb(aa);
			}
		}
	}
//	cout<<"AAAA";
	if(find(cnt2,cnt3)==-1) cout<<"No\n";
	else
	{
		cout<<"Yes\n"<<ans.size()<<"\n";
		for(auto x:ans)
		{
			cout<<x.k<<" ";
			if(x.k==2) cout<<x.a<<" "<<x.b<<"\n";
			else cout<<x.a<<" "<<x.b<<" "<<x.c<<"\n";
		}
	}
}
signed main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int _;
	cin>>_;
	while(_--) solve();
	return 0;
}
/*
1
8
1 1 1 2 2 2 3 6



提交前检查：
ll.
re. ce. /0 越界越界越界！！！！
多测清空
算空间

*/
