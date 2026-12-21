#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int T;
int n;
struct Node
{
	int x,id;
	bool operator <(const Node &ot)const{return x<ot.x;}
};
Node a[N];
int S;
struct node
{
	int a,b;
	bool operator <(const node &ot)const{return ((a!=ot.a)?(a<ot.a):(b<ot.b));}
};
priority_queue<node> q;
map<node,vector<int>> mp;
vector<vector<int>> ans;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--)
	{
		ans.clear();
		while(!q.empty())q.pop();
		mp.clear();
		cin>>n;
		for(int i=1;i<=n;i++)cin>>a[i].x;
		for(int i=1;i<=n;i++)a[i].id=i;
		sort(a+1,a+1+n);
		S=0;
		for(int i=1;i<=n;i++)S+=a[i].x;
		bool bl=0;
		for(int i=1;i<=n;i++)
		{
			int pos=i;
			for(int j=i+1;j<=n;j++)
			{
				if(a[j].x==a[j-1].x)pos=j;
				else break;
			}
			if(S%a[i].x)
			{
				cout<<"NO\n";
				bl=1;
				break; 
			}
			else 
			{
				int now=S/a[i].x;
				int cnt2=0,cnt3=0;
				while(now%2==0)cnt2++,now/=2;
				while(now%3==0)cnt3++,now/=3;
				if(now!=1)
				{
					cout<<"NO\n";
					bl=1;
					break;
				}
				vector<int> vc;
				for(int j=i;j<=pos;j++)vc.push_back(a[j].id);
				mp[{cnt2,cnt3}]=vc;
				q.push({cnt2,cnt3});
			}
			i=pos;
		}
		if(bl)continue;
		while(!q.empty())
		{
			node pr=q.top();
			q.pop();
			if(!pr.a&&!pr.b)break;
			sort(mp[pr].begin(),mp[pr].end());
			if(!pr.a)
			{
				if(mp[pr].size()%3==0)
				{
					for(int i=0;i<mp[pr].size();i+=3)
					{
						if(!mp.count({pr.a,pr.b-1}))q.push({pr.a,pr.b-1});
						mp[{pr.a,pr.b-1}].push_back(mp[pr][i]);
						ans.push_back({3,mp[pr][i],mp[pr][i+1],mp[pr][i+2]});
					}
				}
				else
				{
					cout<<"NO\n";
					bl=1;
					break;
				}
				continue;
			}
			if(!pr.b)
			{
				if(mp[pr].size()%2==0)
				{
					for(int i=0;i<mp[pr].size();i+=2)
					{
						if(!mp.count({pr.a-1,pr.b}))q.push({pr.a-1,pr.b});
						mp[{pr.a-1,pr.b}].push_back(mp[pr][i]);
						ans.push_back({2,mp[pr][i],mp[pr][i+1]});
					}
				}
				else
				{
					cout<<"NO\n";
					bl=1;
					break;
				}
				continue;
			}
			
			int st=0;
			while(st+5<mp[pr].size())
			{
				if(!mp.count({pr.a-1,pr.b-1}))q.push({pr.a-1,pr.b-1});
				mp[{pr.a-1,pr.b-1}].push_back(mp[pr][st]);
				ans.push_back({3,mp[pr][st],mp[pr][st+1],mp[pr][st+2]});
				ans.push_back({3,mp[pr][st+3],mp[pr][st+4],mp[pr][st+5]});
				ans.push_back({2,mp[pr][st],mp[pr][st+3]});
				st+=6;
			}
			if(mp[pr].size()-st==2)
			{
				if(!mp.count({pr.a-1,pr.b}))q.push({pr.a-1,pr.b});
				mp[{pr.a-1,pr.b}].push_back(mp[pr][st]);
				ans.push_back({2,mp[pr][st],mp[pr][st+1]});
				st+=2;
			}
			else if(mp[pr].size()-st==3)
			{
				if(!mp.count({pr.a,pr.b-1}))q.push({pr.a,pr.b-1});
				mp[{pr.a,pr.b-1}].push_back(mp[pr][st]);
				ans.push_back({3,mp[pr][st],mp[pr][st+1],mp[pr][st+2]});
				st+=3;
			}
			else if(mp[pr].size()-st==4)
			{
				if(!mp.count({pr.a-1,pr.b}))q.push({pr.a-1,pr.b});
				mp[{pr.a-1,pr.b}].push_back(mp[pr][st]);
				ans.push_back({2,mp[pr][st],mp[pr][st+1]});
				st+=2;
				
				
				if(!mp.count({pr.a-1,pr.b}))q.push({pr.a-1,pr.b});
				mp[{pr.a-1,pr.b}].push_back(mp[pr][st]);
				ans.push_back({2,mp[pr][st],mp[pr][st+1]});
				st+=2;
			}
			else if(mp[pr].size()-st==5)
			{
				if(!mp.count({pr.a-1,pr.b}))q.push({pr.a-1,pr.b});
				mp[{pr.a-1,pr.b}].push_back(mp[pr][st]);
				ans.push_back({2,mp[pr][st],mp[pr][st+1]});
				st+=2;
				
				if(!mp.count({pr.a,pr.b-1}))q.push({pr.a,pr.b-1});
				mp[{pr.a,pr.b-1}].push_back(mp[pr][st]);
				ans.push_back({3,mp[pr][st],mp[pr][st+1],mp[pr][st+2]});
				st+=3;
			}
			else if(mp[pr].size()-st!=0)
			{
				cout<<"NO\n";
				bl=1;
				break;
			}
		}
		if(!bl)
		{
			cout<<"YES\n";
			cout<<ans.size()<<'\n';
			for(vector<int> x:ans)
			{
				for(int y:x)cout<<y<<' ';
				cout<<'\n';
			}
		}
	}
	
	
	
	return 0;
}