#include <bits/stdc++.h>
#define psb push_back
#define SZ(vec) ((int)vec.size())

using namespace std;

typedef long long ll;
const int N = 200010;
int n; ll a[N]; map<ll,vector<int> > mp; unordered_map<ll,int> buc;
struct stu { int op, x, y, z; }; vector<stu> ans;

void solve()
{
	cin >> n; mp.clear();
	for (int i=1;i<=n;i++) cin >> a[i], mp[a[i]].psb(i);
	
	ans.clear();
	for (auto [x, vec] : mp)
	{
		sort(vec.begin(), vec.end());
		//cout << x << "---> "; for (int i : vec) cout << i << " "; cout << "\n";
		int cnt=SZ(vec);
		if (cnt==1) break;
		if (cnt & 1)
		{
			int u=vec.back(); vec.pop_back();
			int v=vec.back(); vec.pop_back();
			int w=vec.back(); vec.pop_back();
			//cout << "3 " << w << " " << v << " " << u << "\n";
			ans.psb({3,w,v,u});
			mp[3ll*x].psb(w);
			a[w]=3ll*x, a[v]=a[u]=0;
		}
		if (SZ(vec))
		{
			for (int i=0;i<SZ(vec);i+=2) 
			{
				//cout << "2 " << vec[i] << " " << vec[i+1] << "\n";
				ans.psb({2,vec[i],vec[i+1],0});
				mp[2ll*x].psb(vec[i]); a[vec[i]]=2ll*x, a[vec[i+1]]=0;
			}
		}
	}
	buc.clear(); int cur=0;
	for (int i=1;i<=n;i++) if (a[i]) cur+=!buc.count(a[i]), buc[a[i]]++;
	if (cur > 1) { cout << "No\n"; return; }
	
	cout << "Yes\n" << SZ(ans) << "\n";
	for (auto [op,x,y,z] : ans)
	{
		if (op==2) cout << op << " " << x << " " << y << "\n";
		else cout << op << " " << x << " " << y << " " << z << "\n";
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T; cin >> T; while (T--) solve();
	
	return 0;
}

