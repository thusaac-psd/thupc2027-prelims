#include<bits/stdc++.h>
#define int long long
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
#define piii pair<int,pair<int,int> >
int a[1008617];
void solve()
{
	int n;
	cin>>n;
	map<int,vector<int>,less<int> > mp;
	for(int i=0;i<n;i++)cin>>a[i];
	for(int i=0;i<n;i++)mp[a[i]].push_back(i);
//	for(auto x:mp)
//	{
//		cout<<mp.begin()->first<<'\n';
//	}
	vector<piii> a1;
	bool ans=true;
	while(mp.size()>1||mp.begin()->second.size()>1)
	{
		auto it=mp.begin();
		int v=it->first;
//		cout<<v<<'\n';
		auto& vec=it->second;
		int c=vec.size();
		if(vec.size()==1)
		{
			ans=false;
			break;
		}
		int x=0,y=0;
		if(mp.count(3*v))
		{
			if(c%3==0)
			{
				y=c/3;
			}
			else if(c%3==1)
			{
				y=(c-4)/3;
				x=2;
			}
			else 
			{
				y=(c-2)/3;
				x=1;
			}
		}
		else if(mp.count(2*v))
		{
			if(c%2==0)
			{
				x=c/2;
			}
			else
			{
				x=(c-3)/2;
				y=1;
			}
		}
		else
		{
			//显然的，如果是6则这个策略不对 
			if(c%3==0&&c%2!=0)
			{
				y=c/3;
			}
			else if(c%2==0)
			{
				x=c/2;
			}
			else
			{
				x=(c-3)/2;
				y=1;
			}
		}
		for(int i=0;i<x;i++)
		{
			int xx=vec.back();
			vec.pop_back();
			int yy=vec.back();
			vec.pop_back();
			if(xx>yy)swap(xx,yy);
			a1.push_back({xx,{yy,-1}});
			mp[2*v].push_back(xx);
		}
		for(int i=0;i<y;i++)
		{
			int xx=vec.back();
			vec.pop_back();
			int yy=vec.back();
			vec.pop_back();
			int zz=vec.back();
			vec.pop_back();
			if(xx>yy)swap(xx,yy);
			if(yy>zz)swap(yy,zz);
			if(xx>yy)swap(xx,yy);
			a1.push_back({xx,{yy,zz}});
			mp[3*v].push_back(xx);
		}
		mp.erase(it);
	}
	if(ans)
	{
		cout<<"Yes\n";
		cout<<a1.size()<<'\n';
		for(auto x:a1)
		{
			if(x.second.second==-1)cout<<"2 "<<x.first+1<<' '<<x.second.first+1<<'\n';
			else cout<<"3 "<<x.first+1<<' '<<x.second.first+1<<' '<<x.second.second+1<<'\n';
		}
	}
	else
	{
		cout<<"No\n";
	}
}
signed main()
{
	int T;
	cin>>T;
	while(T--)
	{
		solve();
	}
	return 0;
}
