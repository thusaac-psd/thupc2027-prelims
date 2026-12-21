#include<bits/stdc++.h>
using namespace std;
long long get_base(long long val)
{
	while(val%2==0)
	{
		val/=2;
	}
	while(val%3==0)
	{
		val/=3;
	}
	return val;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		int n;
		cin>>n;
		vector<long long>a(n);
		long long s=0;
		for(int i=0;i<n;i++)
		{
			cin>>a[i];
			s+=a[i];
		}
		long long base=get_base(a[0]);
		int flag=1;
		for(int i=1;i<n;i++)
		{
			if(get_base(a[i])!=base)
			{
				flag=0;
				break;
			}
		}
		if(flag==0)
		{
			cout<<"No"<<"\n";
			continue;
		}
		int tar_x=0,tar_y=0;
		long long ts=s;
		while(ts%2==0)
		{
			ts/=2;
			tar_x++;
		}
		while(ts%3==0)
		{
			ts/=3;
			tar_y++;
		}
		if(ts!=base)
		{
			cout<<"No"<<"\n";
			continue;
		}
		set<int>bags[65][65];
		for(int i=0;i<n;i++)
		{
			long long val=a[i];
			int x=0,y=0;
			while(val%2==0)
			{
				val/=2;
				x++;
			}
			while(val%3==0)
			{
				val/=3;
				y++;
			}
			bags[x][y].insert(i+1);
		}
		map<pair<int,int>,pair<int,int>>ways[65][65];
		int tmp=bags[0][0].size();
		for(int b=0;b<=tmp/3;b++)
		{
			if((tmp-3*b)%2==0)
			{
				int av=(tmp-3*b)/2;
				if(tar_x==0&&av>0)
				{
					continue;
				}
				if(tar_y==0&&b>0)
				{
					continue;
				}
				ways[0][0][{av,b}]={-1,-1};
			}
		}
		for(int x=0;x<=tar_x;x++)
		{
			for(int y=0;y<=tar_y;y++)
			{
				if(x==0&&y==0)
				{
					continue;
				}
				vector<pair<int,int>>pre;
				if(x>0)
				{
					vector<pair<int,int>>v1;
					for(auto p:ways[x-1][y])
					{
						v1.push_back({p.first.first,0});
					}
					for(int i=0;i<v1.size();i++)
					{
						pre.push_back(v1[i]);
					}
				}
				else
				{
					pre.push_back({0,0});
				}
				vector<pair<int,int>>pre2;
				for(int i=0;i<pre.size();i++)
				{
					if(y>0)
					{
						vector<pair<int,int>>v2;
						for(auto p:ways[x][y-1])
						{
							v2.push_back({pre[i].first,p.first.second});
						}
						for(int j=0;j<v2.size();j++)
						{
							pre2.push_back(v2[j]);
						}
					}
					else
					{
						pre2.push_back(pre[i]);
					}
				}
				int init=bags[x][y].size();
				for(int i=0;i<pre2.size();i++)
				{
					int c=init+pre2[i].first+pre2[i].second;
					if(x==tar_x&&y==tar_y)
					{
						continue;
					}
					for(int b=0;b<=c/3;b++)
					{
						if((c-3*b)%2==0)
						{
							int av=(c-3*b)/2;
							if(x==tar_x&&av>0)
							{
								continue;
							}
							if(y==tar_y&&b>0)
							{
								continue;
							}
							if(ways[x][y].find({av,b})==ways[x][y].end())
							{
								ways[x][y][{av,b}]={pre2[i].first,pre2[i].second};
							}
						}
					}
				}
			}
		}
		int ok=0;
		int end_a=-1,end_b=-1;
		if(tar_x==0&&tar_y==0)
		{
			if(bags[0][0].size()==1)
			{
				ok=1;
			}
		}
		else
		{
			vector<pair<int,int>>pre;
			if(tar_x>0)
			{
				vector<pair<int,int>>v1;
				for(auto p:ways[tar_x-1][tar_y])
				{
					v1.push_back({p.first.first,0});
				}
				for(int i=0;i<v1.size();i++)
				{
					pre.push_back(v1[i]);
				}
			}
			else
			{
				pre.push_back({0,0});
			}
			vector<pair<int,int>>pre2;
			for(int i=0;i<pre.size();i++)
			{
				if(tar_y>0)
				{
					vector<pair<int,int>>v2;
					for(auto p:ways[tar_x][tar_y-1])
					{
						v2.push_back({pre[i].first,p.first.second});
					}
					for(int j=0;j<v2.size();j++)
					{
						pre2.push_back(v2[j]);
					}
				}
				else
				{
					pre2.push_back(pre[i]);
				}
			}
			int init=bags[tar_x][tar_y].size();
			for(int i=0;i<pre2.size();i++)
			{
				if(init+pre2[i].first+pre2[i].second==1)
				{
					ok=1;
					end_a=pre2[i].first;
					end_b=pre2[i].second;
					break;
				}
			}
		}
		if(ok==0)
		{
			cout<<"No"<<"\n";
			continue;
		}
		cout<<"Yes"<<"\n";
		int in_a[65][65],in_b[65][65];
		int out_a[65][65],out_b[65][65];
		memset(in_a,0,sizeof(in_a));
		memset(in_b,0,sizeof(in_b));
		memset(out_a,0,sizeof(out_a));
		memset(out_b,0,sizeof(out_b));
		if(tar_x>0||tar_y>0)
		{
			in_a[tar_x][tar_y]=end_a;
			in_b[tar_x][tar_y]=end_b;
		}
		for(int x=tar_x;x>=0;x--)
		{
			for(int y=tar_y;y>=0;y--)
			{
				if(x==tar_x&&y==tar_y)
				{
					continue;
				}
				int ao=(x+1<=tar_x)?in_a[x+1][y]:0;
				int bo=(y+1<=tar_y)?in_b[x][y+1]:0;
				pair<int,int>nxt=ways[x][y][{ao,bo}];
				in_a[x][y]=nxt.first;
				in_b[x][y]=nxt.second;
				out_a[x][y]=ao;
				out_b[x][y]=bo;
			}
		}
		vector<string>ans;
		for(int x=0;x<=tar_x;x++)
		{
			for(int y=0;y<=tar_y;y++)
			{
				if(x==tar_x&&y==tar_y)
				{
					continue;
				}
				int va=out_a[x][y];
				int vb=out_b[x][y];
				for(int k=0;k<va;k++)
				{
					int u=*bags[x][y].begin();
					bags[x][y].erase(bags[x][y].begin());
					int v=*bags[x][y].begin();
					bags[x][y].erase(bags[x][y].begin());
					ans.push_back("2 "+to_string(u)+" "+to_string(v));
					bags[x+1][y].insert(min(u,v));
				}
				for(int k=0;k<vb;k++)
				{
					int u=*bags[x][y].begin();
					bags[x][y].erase(bags[x][y].begin());
					int v=*bags[x][y].begin();
					bags[x][y].erase(bags[x][y].begin());
					int w=*bags[x][y].begin();
					bags[x][y].erase(bags[x][y].begin());
					ans.push_back("3 "+to_string(u)+" "+to_string(v)+" "+to_string(w));
					bags[x][y+1].insert(min(min(u,v),w));
				}
			}
		}
		cout<<ans.size()<<"\n";
		for(int i=0;i<ans.size();i++)
		{
			cout<<ans[i]<<"\n";
		}
	}
	return 0;
}