#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+5;
int n;
unordered_map<int,int>mp,c2,c3;
struct node
{
	int val,id;
	bool operator <(const node &b)const
	{
		return val==b.val?id>b.id:val>b.val; 
	}
}a[maxn];
int sc[maxn];
void solve()
{
	mp.clear();
	c2.clear();
	c3.clear();
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i].val;
	int sum=0;
	for(int i=1;i<=n;i++)a[i].id=i,sum+=a[i].val,mp[a[i].val]++;
	priority_queue<int> q;
	q.push(sum);int sy=0,ans=0;
	while(q.size()<n-sy)
	{
		int u=q.top();q.pop();
		if(u%2==0&&mp[u/2])
		{
			int jj=min(2ll,mp[u/2]);
			sy+=jj;
			c2[u]++;ans++;
			mp[u/2]-=jj;
			for(int i=1;i<=2-jj;i++)q.push(u/2);
		}
		else if(u%3==0&&mp[u/3])
		{
			int jj=min(3ll,mp[u/3]);
			sy+=jj;
			c3[u]++;ans++;
			mp[u/3]-=jj;
			for(int i=1;i<=3-jj;i++)q.push(u/3);
		}
		else if(sum%3!=0&&sum%2!=0)
		{
			cout<<"No\n";
			return ;
		}
		else if(sum%2==0)
		{
			c2[u]++;ans++;
			q.push(u/2);
			q.push(u/2);
		}
		else
		{
			c3[u]++;ans++;
			q.push(u/3);
			q.push(u/3);
			q.push(u/3);
		}
	}
	while(!q.empty())
	{
		int u=q.top();
		q.pop();
		if(mp[u]==0)
		{
			cout<<"No\n";
			return ;
		}
		mp[u]--;
		sy++;
	}
	if(sy!=n)
	{
		cout<<"No\n";
		return ;
	}
	priority_queue<node> qq;
	for(int i=1;i<=n;i++)
	{
		qq.push(a[i]);
	}
	cout<<"Yes\n";
	cout<<ans<<'\n';
	while(qq.size()>1)
	{
		node u=qq.top();qq.pop();
		if(c3[u.val*3])
		{
			node v=qq.top();qq.pop();
			node w=qq.top();qq.pop();
			cout<<3<<' '<<u.id<<' '<<v.id<<' '<<w.id<<'\n';
			c3[u.val*3]--;u.val*=3;
			qq.push(u);
		}
		else
		{
			node v=qq.top();qq.pop();
			cout<<2<<' '<<u.id<<' '<<v.id<<'\n';
			c2[u.val*2]--;u.val*=2;
			qq.push(u);
		}
	}
	return ;
}
signed main()
{
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--)
	{
		solve();
	}
}