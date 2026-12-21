#include<bits/stdc++.h>
using namespace std;
map<long long,vector<long long> >mp;
vector<vector<long long> >ans;
long long T,n;
struct node{
	long long sz,x,y,id;
}a[200005];
long long wl[65][45];
long long cnt2[65][45];
long long cnt3[65][45];
vector<long long>d[65][45];
inline bool check(long long X,long long Y,long long mode){
	memset(cnt2,0,sizeof(cnt2));
	memset(cnt3,0,sizeof(cnt3));
	long long i,j,k;
	for(i=0;i<=X;i++)
	{
		for(j=0;j<=Y;j++)
		{
			long long nw=wl[i][j];
			long long in2=(i>0?cnt2[i-1][j]:0);
			long long in3=(j>0?cnt3[i][j-1]:0);
			long long cz=(i==X&&j==Y);
			long long es=nw+in2+in3-cz;
			if(es<0||es==1)
			{
				return false;
			}
			if(es==0)
			{
				continue;
			}
			long long mx3=es/3;
			long long chs=-1;
			for(k=0;k<=mx3;k++)
			{
				long long _3=(mode==0?k:mx3-k);
				if((_3&1)!=(es&1))
				{
					continue;
				}
				long long _2=(es-3*_3)/2;
				if(_2<0)
				{
					continue;
				}
				if(i==X&&_2!=0)
				{
					continue;
				}
				if(j==Y&&_3!=0)
				{
					continue;
				}
				long long nw_=wl[i][j+1]+(i>0?cnt2[i-1][j+1]:0);
				long long d_=(i==X&&j+1==Y);
				long long es_=nw_+_3-d_;
				if(d_)
				{
					if(es_!=0)
					{
						continue;
					}
				}
				else
				{
					if(es_==1)
					{
						continue;
					}
				}
				chs=_3;
				break;
			}
			cnt2[i][j]=(es-3*chs)/2;
			cnt3[i][j]=chs;
		}
	}
	for(j=0;j<=Y;j++)
	{
		if(cnt2[X][j]!=0)
		{
			return false;
		}
	}
	for(i=0;i<=X;i++)
	{
		if(cnt3[i][Y]!=0)
		{
			return false;
		}
	}
	return true;
}
int main(){

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>T;
	while(T--)
	{
		cin>>n;
		long long i,j,k,yz=-1,mxx=0,mxy=0,sum=0;
		ans.clear();
		bool flag=true;
		for(i=1;i<=n;i++)
		{
			long long sr,ppp,x=0,y=0;
			cin>>sr;
			ppp=sr;
			while(sr%2==0)
			{
				sr/=2;
				x++;
			}
			while(sr%3==0)
			{
				sr/=3;
				y++;
			}
			if(yz==-1)
			{
				yz=sr;
			}
			else if(yz!=sr)
			{
				flag=false;
			}
			a[i]={ppp,x,y,i};
			mxx=max(mxx,x);
			mxy=max(mxy,y);
			sum+=ppp;
		}
		if(!flag)
		{
			cout<<"No\n";
			continue;
		}
		long long ls=sum,x=0,y=0;
		while(ls%2==0)
		{
			ls/=2;
			x++;
		}
		while(ls%3==0)
		{
			ls/=3;
			y++;
		}
		if(ls!=yz)
		{
			cout<<"No\n";
			continue;
		}
		if(mxx>x||mxy>y)
		{
			cout<<"No\n";
			continue;
		}
		memset(wl,0,sizeof(wl));
		for(i=1;i<=n;i++)
		{
			wl[a[i].x][a[i].y]++;
		}
		if(!check(x,y,0)&&!check(x,y,1))
		{
			cout<<"No\n";
			continue;
		}
		for(i=0;i<=x;i++)
		{
			for(j=0;j<=y;j++)
			{
				d[i][j].clear();
			}
		}
		for(i=1;i<=n;i++)
		{
			d[a[i].x][a[i].y].push_back(a[i].id);
		}
		for(i=0;i<=x;i++)
		{
			for(j=0;j<=y;j++)
			{
				for(k=0;k<cnt2[i][j];k++)
				{
					long long sz1=d[i][j].back();
					d[i][j].pop_back();
					long long sz2=d[i][j].back();
					d[i][j].pop_back();
					ans.push_back({sz1,sz2});
					d[i+1][j].push_back(min(sz1,sz2));
				}
				for(k=0;k<cnt3[i][j];k++)
				{
					long long sz1=d[i][j].back();
					d[i][j].pop_back();
					long long sz2=d[i][j].back();
					d[i][j].pop_back();
					long long sz3=d[i][j].back();
					d[i][j].pop_back();
					ans.push_back({sz1,sz2,sz3});
					d[i][j+1].push_back(min(sz1,min(sz2,sz3)));
				}
			}
		}
		cout<<"Yes\n";
		cout<<ans.size()<<"\n";
		for(i=0;i<ans.size();i++)
		{
			cout<<ans[i].size()<<" ";
			for(j=0;j<ans[i].size();j++)
			{
				cout<<ans[i][j]<<" ";
			}
			cout<<"\n";
		}
	}

	return 0;
}
