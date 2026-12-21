#include<bits/stdc++.h>
#define N 200200
#define M 65
#define int long long
int read()
{
    int x=0,f=0; char ch=getchar();
    while(ch<'0'||ch>'9')f|=ch=='-',ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return f?-x:x;
}

int n,left;
const int m=60;
std::vector<int>vec[M][M];
std::vector<std::vector<int>>ans;

void merge2(int i,int j)
{
	int x=vec[i][j].back(); vec[i][j].pop_back();
	int y=vec[i][j].back(); vec[i][j].pop_back();
	ans.push_back({2,x,y});
	vec[i+1][j].push_back(x);
	--left;
}

void merge3(int i,int j)
{
	int x=vec[i][j].back(); vec[i][j].pop_back();
	int y=vec[i][j].back(); vec[i][j].pop_back();
	int z=vec[i][j].back(); vec[i][j].pop_back();
	ans.push_back({3,x,y,z});
	vec[i][j+1].push_back(x);
	left-=2;
}

void work()
{
	n=read();
	for(int i=0,j;i<=m;++i)for(j=0;j<=m;++j)
		vec[i][j].clear();
	std::set<int>S;
	for(int i=1,c2,c3;i<=n;++i)
	{
		int a=read();
		c2=c3=0;
		while(a%2==0) a/=2,++c2;
		while(a%3==0) a/=3,++c3;
		vec[c2][c3].push_back(i);
		S.insert(a);
	}
	if(S.size()>1) return puts("NO"),void();
	ans.clear(),left=n;
	for(int i=0,j;i<=m;++i)
	{
		int cnt=0;
		for(j=0;j<=m;++j) cnt+=vec[i][j].size();
		if(cnt==left)
		{
			int x=0,remains=0;
			for(j=0;j<m;++j)
			{
				x+=vec[i][j].size();
				remains+=x%3;
				x/=3;
			}
			if(remains==1)
			{
				for(j=0;j<m;++j) while(vec[i][j].size()>=3)
					merge3(i,j);
				break;
			}else
			{
				for(j=0;j<=m;++j)
				{
					if(vec[i][j].size()&1) return puts("NO"),void();
					while(vec[i][j].size()) merge2(i,j);	
				}
			}
			continue;
		}
		static int buf[M],*c=buf+1;
		for(j=-1;j<=m;++j) c[j]=0;
		for(j=m;~j;--j)
		{
			if(c[j]>left) return puts("NO"),void();
			if(c[j]*3>=vec[i][j].size()) c[j-1]+=c[j]*3-vec[i][j].size();
			else if((vec[i][j].size()-c[j]*3)&1) ++c[j-1];
		}			
		if(c[-1]) return puts("NO"),void();
		for(j=0;j<=m;++j) while(c[j]--) merge3(i,j);
		for(j=0;j<=m;++j) while(vec[i][j].size()) merge2(i,j);
	}
	puts("YES");
	printf("%lld\n",(int)ans.size());
	for(auto ansi:ans)
	{
		for(auto x:ansi) printf("%lld ",x);
		puts("");
	}
	assert(left==1);
}

main()
{
	for(int t=read();t--;work());
}