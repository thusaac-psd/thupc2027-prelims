#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,n,a[200005],sum;
int dfs(int val,multiset<pair<int,int> > &num,vector<string> &op)
{
	auto it = num.lower_bound({val,-1});
	if(it != num.end() && it->first == val)
	{
		int id = it->second;
		num.erase(it);
		return id;
	}
	if(val%2 == 0)
	{
		int x = dfs(val/2,num,op);
		if(x != -1)
		{
			int y = dfs(val/2,num,op);
			if(y != -1)
			{
				int i = min(x,y),j = max(x,y);
				op.push_back("2 "+to_string(i)+" "+to_string(j));
				return i;
			}
			num.insert({val/2,x});
		}
	}
	if(val%3 == 0)
	{
		int x = dfs(val/3,num,op);
		if(x != -1)
		{
			int y = dfs(val/3,num,op);
			if(y != -1)
			{
				int z = dfs(val/3,num,op);
				if(z != -1)
				{
					int i = min(min(x,y),z),k = max(max(x,y),z),j = x+y+z-i-k;
					op.push_back("3 "+to_string(i)+" "+to_string(j)+" "+to_string(k));
					return i;
				}
				num.insert({val/3,y});
			}
			num.insert({val/3,x});
		}
	}
	return -1;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while(T--)
	{
		cin >> n;
		sum = 0;
		multiset<pair<int,int> > num;
		for(int i = 1;i <= n;i++)
		{
			cin >> a[i];
			sum += a[i];
			num.insert({a[i],i});
		}
		vector<string> op;
		int res = dfs(sum,num,op);
		if(res == -1) cout << "No\n";
		else
		{
			cout << "Yes\n" << op.size() << "\n";
			for(auto i:op) cout << i << "\n";
		}
	}
	return 0;
}