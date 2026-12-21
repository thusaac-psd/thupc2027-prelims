#include <bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
int n,sum,del[maxn];
string s;
struct range
{
	int l,r,sz;
}ans[maxn];
queue<range>tmp,ls;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	tmp.push({1,n,n});
	while(!tmp.empty())
	{
		while(tmp.size()>1)
		{
			range p1=tmp.front();
			tmp.pop();
			range p2=tmp.front();
			tmp.pop();
			ans[++sum]={p1.r-p1.sz/2+1,p2.l+p2.sz/2-1,0};
			range nw={p1.l,p1.r-p1.sz/2,p1.sz-p1.sz/2},nw2={p1.r-p1.sz/2+1,p1.r,p1.sz/2};
			if(nw.sz>1)ls.push(nw);
			if(nw2.sz>1)ls.push(nw2);
			nw={p2.l,p2.l+p2.sz/2-1,p2.sz/2},nw2={p2.l+p2.sz/2,p2.r,p2.sz-p2.sz/2};
			if(nw.sz>1)ls.push(nw);
			if(nw2.sz>1)ls.push(nw2);
		}
		if(!tmp.empty())
		{
			range p1=tmp.front();
			tmp.pop();
			ans[++sum]={p1.l,p1.l+p1.sz/2-1,0};
			range nw={p1.l,p1.l+p1.sz/2-1,p1.sz/2},nw2={p1.l+p1.sz/2,p1.r,p1.sz-p1.sz/2};
			if(nw.sz>1)ls.push(nw);
			if(nw2.sz>1)ls.push(nw2);
		}
		while(!ls.empty())
		{
//			cout<<ls.front().l<<' '<<ls.front().r<<' '<<ls.front().sz<<'\n';
			tmp.push(ls.front());
			ls.pop();
		}
	}
	cout<<sum;
	for(int i=1;i<=sum;i++)cout<<'\n'<<ans[i].l<<' '<<ans[i].r;
	cout<<endl;
	cin>>s;
	for(int i=1;i<=sum;i++)
	{
		if(s[i-1]=='1')
		{
			del[1]++;
			del[ans[i].l]--;
			del[ans[i].r+1]++;
			del[n+1]--;
		}
		else
		{
			del[ans[i].l]++;
			del[ans[i].r+1]--;
		}
	}
	for(int i=1;i<=n;i++)del[i]+=del[i-1];
	for(int i=1;i<=n;i++)
	{
		if(!del[i])
		{
			cout<<i<<endl;
			break;
		}
	}
	return 0;
}
