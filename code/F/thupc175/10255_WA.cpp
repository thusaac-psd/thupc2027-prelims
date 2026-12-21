#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e5+5;
ll a[N];
vector<int> cnt[65][65];
int sz[65];
struct node{
	int a,b,c;
	node(int _a=0,int _b=0,int _c=0)
	{
		a=_a,b=_b,c=_c;
	}
};
vector<node> ans;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int T;
	cin>>T;
	while(T--)
	{
		int n;
		cin>>n;
		for(int i=0;i<=60;i++) 
			for(int j=0;j<=60;j++)
				cnt[i][j].clear();
		ll sum=0;
		ll d=-1;
		bool flag=1;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			sum+=a[i];
			int x=0;
			while(a[i]%2==0) x++,a[i]/=2;
			int y=0;
			while(a[i]%3==0) y++,a[i]/=3;
			if(d==-1||a[i]==d) d=a[i]; 
			else flag=0;
			cnt[x][y].push_back(i);
		}
	//	cout<<"OK"<<endl;
		int x=0,y=0;
		while(sum%2==0) sum/=2,x++;
		while(sum%3==0) sum/=3,y++;
		if(d==-1||sum==d) d=sum;
		else flag=0;
		for(int i=0;i<=60;i++)
			for(int j=0;j<=60;j++)
				if(cnt[i][j].size()&&(i>x||j>y)) flag=0;
		if(!flag) 
		{
			cout<<"No\n";
			continue;
		}
		ans.clear();
		for(int i=0;i<=x;i++)
		{
			for(int j=0;j<=y;j++)
			{
//				if(cnt[i][j].size()&1)
//				{
//				//	cout<<"!"<<i<<' '<<j<<' '<<cnt[i][j].size()<<' '<<x<<' '<<y<<endl;
//					if(i==x&&j==y) break;
//					if(j==y)
//					{
//						flag=0;
//						break;
//					}
//					if(cnt[i][j].size()==1)
//					{
//					//	cout<<"OK"<<endl;
//						flag=0;
//						break;
//					}
//					int a=cnt[i][j].back();
//					cnt[i][j].pop_back();
//					int b=cnt[i][j].back();
//					cnt[i][j].pop_back();
//					int c=cnt[i][j].back();
//					cnt[i][j].pop_back();
//					ans.push_back(node(a,b,c));
//					cnt[i][j+1].push_back(min(a,min(b,c)));
//				}
//				for(int k=0;k<cnt[i][j].size();k+=2)
//				{
//					ans.push_back(node(cnt[i][j][k],cnt[i][j][k+1],-1));
//					cnt[i+1][j].push_back(min(cnt[i][j][k],cnt[i][j][k+1]));
//				}
//				cnt[i][j].clear();
			}
			ll nw=(i==x);
			for(int j=y-(i==x);j>=0;j--)
			{
				
				sz[j]=nw;
				nw*=3;
			//	cout<<i<<' '<<j<<' '<<nw<<endl;
				if(nw>=cnt[i][j].size()) nw=nw-cnt[i][j].size();
				else nw=((nw^cnt[i][j].size()^(i==x&&j==y))&1);
			}
			if(nw)
			{
			//	cout<<"!"<<endl;
				flag=0;
				break;
			}
			for(int j=0;j<=y-(i==x);j++)
			{
				while(sz[j]) 
				{
					int a=cnt[i][j].back();
					cnt[i][j].pop_back();
					int b=cnt[i][j].back();
					cnt[i][j].pop_back();
					int c=cnt[i][j].back();
					cnt[i][j].pop_back();
					ans.push_back(node(a,b,c));
					cnt[i][j+1].push_back(min(a,min(b,c)));
					sz[j]--;
				}
				//assert((i==x&&j==y)||(~cnt[i][j].size()&1));
				for(int k=0;k<cnt[i][j].size();k+=2) 
				{
					int a=cnt[i][j][k],b=cnt[i][j][k+1];
					ans.push_back(node(a,b,-1));
				//	if(b==0) cout<<"???"<<i<<' '<<j<<endl;
					cnt[i+1][j].push_back(min(a,b));
				}
			}
		}
		if(!flag)
		{
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		cout<<ans.size()<<'\n';
		for(node v:ans)
		{
			if(v.c==-1) cout<<2<<' '<<min(v.a,v.b)<<' '<<max(v.a,v.b)<<'\n';
			else
			{
				if(v.a>v.b) swap(v.a,v.b);
				if(v.b>v.c) swap(v.b,v.c);
				if(v.a>v.b) swap(v.a,v.b);
				cout<<3<<' '<<v.a<<' '<<v.b<<' '<<v.c<<'\n';
			}
//			cout<<v.a<<' '<<v.b;
//			if(v.c!=-1) cout<<' '<<v.c<<'\n';
//			else cout<<'\n';
		}
	}
	
	
}