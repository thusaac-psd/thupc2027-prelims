#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
const int N=2e5+5,K=70;
int n,tot,fl;
ll a[N];
vector<int>vec[K][K];
vector<vector<int>>ans;
int solve(int p,int q,ll v)
{
	if(fl)return -1;
	if(vec[p][q].size()){int x=vec[p][q].back();vec[p][q].pop_back();return x;}
	ll vv=v;
	for(int i=p;i<K;)
	{
		if(vec[i][q].size())
		{
			if((tot+=1)>n){fl=1;return -1;}
			int x=solve(p+1,q,v/2),y=solve(p+1,q,v/2);
			ans.push_back({x,y});
			return min(x,y);
		}
		if(vv%2)break;
		vv/=2,++i;
	}
	vv=v;
	for(int i=q;i<K;)
	{
		if(vec[p][i].size())
		{
			if((tot+=2)>n){fl=1;return -1;}
			int x=solve(p,q+1,v/3),y=solve(p,q+1,v/3),z=solve(p,q+1,v/3);
			ans.push_back({x,y,z});
			return min({x,y,z});
		}
		if(vv%3)break;
		vv/=3,++i;
	}
	if(v%6){fl=1;return -1;}
	if((tot+=5)>n){fl=1;return -1;}
	int r[6];
	for(int i=0;i<6;++i)r[i]=solve(p+1,q+1,v/6);
	int x=min({r[0],r[1],r[2]}),y=min({r[3],r[4],r[5]});
	ans.push_back({r[0],r[1],r[2]});
	ans.push_back({r[3],r[4],r[5]});
	ans.push_back({x,y});
	return min({x,y});
}
void ATRI()
{
	cin>>n;ll s=0;
	for(int i=1;i<=n;++i)cin>>a[i],s+=a[i];
	for(int i=0;i<K;++i)for(int j=0;j<K;++j)vec[i][j].clear();
	for(int i=1;i<=n;++i)
	{
		if(s%a[i]){cout<<"No\n";return;}
		ll v=s/a[i];int x=0,y=0;
		while(!(v%2))++x,v/=2;
		while(!(v%3))++y,v/=3;
		if(v>1){cout<<"No\n";return;}
		vec[x][y].push_back(i);
	}
	fl=0,tot=1,ans.clear(),solve(0,0,s);
	if(fl){cout<<"No\n";return;}
	cout<<"Yes\n";
	cout << ans.size() << endl;
	for(auto v:ans)
	{
		cout<<v.size()<<" ";
		for(int x:v)cout<<x<<" ";
		cout<<"\n";
	}
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;cin>>t;while(t--)ATRI();
	return 0;
}