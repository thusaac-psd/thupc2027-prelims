#include<bits/stdc++.h>
using namespace std;
#define N 200005
#define int long long
namespace lzz
{
	int T,n,a[N];
	int p[64][64];
	int tmp[N],ct;
	vector<int>q[64][64];
	struct kkk{int x,y,z;}; vector<kkk>res;
	int solve(int l,int r)
	{
		if(l==r)return tmp[l];
		int mid=(l+r)>>1,x=solve(l,mid),y=solve(mid+1,r); 
		res.push_back({x,y,0}); return min(x,y);
	}
	void clr()
	{
		res.clear();
		for(int i=0;i<=63;i++)
		{
			for(int j=0;j<=63;j++)p[i][j]=0,q[i][j].clear();
		}
	}
	int main()
	{
		cin>>T;
		while(T--)
		{
			clr(),cin>>n;
			int nd=0,flg=0,all=0;
			for(int i=1;i<=n;i++)
			{
				cin>>a[i],all+=a[i];
				int t2=0,t3=0;
				while(a[i]%2==0)t2++,a[i]/=2;
				while(a[i]%3==0)t3++,a[i]/=3;
				p[t2][t3]++,q[t2][t3].push_back(i);
				if(!nd)nd=a[i]; else if(nd!=a[i])flg=1;
			}
			int sn=0,sm=0;
			while(all%2==0)sn++,all/=2;
			while(all%3==0)sm++,all/=3;
			if(all!=nd)flg=1;
//			cout<<"$$"<<sn<<" "<<sm<<endl;
//			for(int i=0;i<=sn;i++)
//			{
//				for(int j=0;j<=sm;j++)cout<<p[i][j]<<' ';
//				cout<<endl;
//			}
//			cout<<"%%"<<p[0][0]<<endl;
			for(int j=0;j<sm;j++)//向前 
			{
				for(int i=sn;i>=0;i--)
				{
//					cout<<"))"<<i<<" "<<j<<" "<<p[i][j]<<" "<<p[0][j]<<endl;
					int o=(3-(p[i][j]%3))%3; p[i][j]+=o;
					if(!o)continue;
//					if(o)cout<<"!!!"<<i<<" "<<j<<endl;
					for(int k=i-1;k>=0;k--)
					{
						int can=p[k][j]/(1ll<<(i-k));
						int s=min(can,o); o-=s,p[k][j]-=s*(1ll<<(i-k));
//						if(s)
//						{
//							cout<<"!!"<<q[k][j].size()<<endl;
//						}
						while(s--)
						{
							ct=0;
							for(int t=1;t<=(1ll<<(i-k));t++)tmp[++ct]=q[k][j].back(),q[k][j].pop_back();
							q[i][j].push_back(solve(1,ct));
						}
					}if(o){flg=1; break;}
				}if(flg)break;
				for(int i=0;i<=sn;i++)
				{
					while(q[i][j].size())
					{
						int x=q[i][j].size()-1;
						res.push_back({q[i][j][x],q[i][j][x-1],q[i][j][x-2]}),q[i][j+1].push_back(min(q[i][j][x],min(q[i][j][x-1],q[i][j][x-2]))),p[i][j+1]++;
						q[i][j].pop_back(),q[i][j].pop_back(),q[i][j].pop_back();
					}
				}
			}
			for(int i=0;i<=sn-1;i++)
			{
				if(p[i][sm]&1){flg=1; break;}
				while(q[i][sm].size())
				{
					int x=q[i][sm].size()-1;
					res.push_back({q[i][sm][x],q[i][sm][x-1],0});
					q[i+1][sm].push_back(min(q[i][sm][x],q[i][sm][x-1]));
					q[i][sm].pop_back(),q[i][sm].pop_back();
				}p[i+1][sm]+=p[i][sm]/2;
			}
			if(flg)cout<<"No\n"; 
			else 
			{
				cout<<"Yes\n";
				cout<<res.size()<<'\n';
				for(kkk now:res)
				{
					ct=0;
					tmp[++ct]=now.x,tmp[++ct]=now.y; if(now.z)tmp[++ct]=now.z;
					sort(tmp+1,tmp+ct+1); cout<<ct<<" "; for(int i=1;i<=ct;i++)cout<<tmp[i]<<' '; cout<<'\n';
				}
			}
			
		}
		
		return 0;
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	return lzz::main();
}
/*
2
8
1 1 1 2 2 2 3 6
8
1 1 1 2 2 2 3 6

1
16
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

1
5
12 12 12 12 24
*/