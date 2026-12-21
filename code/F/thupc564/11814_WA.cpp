#include<bits/stdc++.h>
#define int long long 
using namespace std;
int n , a[200010];
unordered_map<int , int> mp;
unordered_map<int , vector<int>> vec;
struct node
{
	int x , y , z;
};
void solve()
{
	scanf("%lld" , &n); set<int> s; mp.clear() , vec.clear();
	vector<node> ans;
	for(int i = 1 ; i <= n ; i ++) scanf("%lld" , &a[i]) , mp[a[i]] ++ , s.insert(a[i]) , vec[a[i]].push_back(i);
	while(s.size())
	{
		int u = *s.begin();
		sort(vec[u].begin() , vec[u].end());
//		printf("u:%lld\n" , u);
		if(mp[u] == 0)
		{
			s.erase(u);
			continue;
		}
		if(mp[u] == 1)
		{
			if(s.size() != 1) return puts("No") , void();
			else break;
		}
		int x = mp[u];
		if(x % 2 == 0)
		{
			s.erase(u);
			s.insert(u * 2);
			mp[u * 2] += x / 2;
			for(int i = 0 ; i < vec[u].size() - 1 ; i += 2) ans.push_back((node){vec[u][i] , vec[u][i + 1] , 0}) , vec[u * 2].push_back(vec[u][i]); 
			vec[u].clear();
		}
		else
		{
			assert(x >= 3); 
//			assert() 
			x -= 3;
			s.erase(u);
			s.insert(u * 2) , s.insert(u * 3);
			mp[u * 2] += x / 2;
			mp[u * 3] ++;
			ans.push_back((node){vec[u][0] , vec[u][1] , vec[u][2]}); vec[u * 3].push_back(vec[u][0]);
			for(int i = 3 ; i < vec[u].size() - 1 ; i += 2) ans.push_back((node){vec[u][i] , vec[u][i + 1] , 0})  , vec[u * 2].push_back(vec[u][i]);
			vec[u].clear();
		}
	}
	puts("Yes");
	for(auto it : ans)
	{
		if(it.z == 0) printf("2 %lld %lld\n" , it.x , it.y);
		else printf("3 %lld %lld %lld\n" , it.x , it.y , it.z);
	}
}
signed main()
{
	int T; scanf("%lld" , &T);
	while(T --) solve();
	return 0;
}
/*
1
8
1 1 1 2 2 2 3 6
*/