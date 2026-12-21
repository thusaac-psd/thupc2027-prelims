#include <bits/stdc++.h>
using namespace std;
#define N 500010
#define ll long long
#define eb emplace_back
#define pii pair<int,int>
#define mp make_pair
#define fi first
#define se second
int T,n;
char s[N];
int a[N];
struct node {int fr,len,c;};
vector<int> ans;
vector<node> p,q;
void rev(int x)
{
//	cout << "rev " << x << endl;
	if (x<1) return;
	for (int i=x-1;i>=1;i-=3) ans.eb(i);
	if (ans.back()==3) ans.eb(1);
}
int main()
{
//	freopen("t1_hack.txt","r",stdin);
//	freopen("t2.txt","w",stdout);
	scanf("%d",&T);
	while (T--)
	{
		int fg=0;
		q.clear();p.clear();
		ans.clear();
		scanf("%d",&n);
		//
//		printf("%d ",n);
		//
		scanf("%s",s+1);
		for (int i=1;i<=n;i++) a[i]=s[i]-'0';
		if (n==1)
		{
			if (a[1]==0) printf("0\n\n");
			else printf("1\n1\n");
			continue;
		}
		if (a[1]!=a[2]&&a[n-1]==a[n])
		{
			fg=1;
			for (int i=1;i<=n/2;i++) swap(a[i],a[n-i+1]);
		}
		a[0]=-1;
		for (int i=1;i<=n;i++)
		{
			if (a[i]!=a[i-1]) q.eb((node){i,1,a[i]});
			else ++q.back().len;
		}
//		for (int t=0;t<=10;t++) cerr << q[t].fr << ' ' << q[t].len << ' ' << q[t].c << endl;
		if (q[0].len<2)
		{
			int pos=-1;
			for (int dw=0;dw<(int)q.size();dw++)
			{
				int i=q[dw].fr,l=q[dw].len;
				if (l>=3) {pos=dw;break;}
			}
			if (pos==-1) {printf("-1\n");continue;}
			q[pos].len-=3;
			ans.eb(q[pos].fr+1);
			q[pos].fr+=3;
			for (int dw=pos-1;dw>0;dw--)
			{
				ans.eb(q[dw].fr+1);
				q[dw].fr+=3;
			}
			q[0].len+=3;
		}
		p=q;q.clear();
		q.eb((node){1,0,0});//q[0].c=0
		for (int dw=0;dw<(int)p.size();dw++)
		{
			if (!p[dw].len) continue;
			if (p[dw].c!=q.back().c) q.eb(p[dw]);
			else q.back().len+=p[dw].len;
		}
//		for (int t=0;t<=10;t++) cerr << q[t].fr << ' ' << q[t].len << ' ' << q[t].c << endl;
//		for (node tmp:q) cerr << tmp.fr << ' ' << tmp.len << ' ' << tmp.c << endl;
		for (int dw=1;dw<(int)q.size();dw++)
		{
			int i=q[dw].fr,l=q[dw].len;
			if (q[dw].c==0) continue;
			if (l%3==0)
			{
				for (int j=i+1;j<=i+l-1;j+=3) ans.eb(j);
			}
			else if (l%3==1)
			{
				if (i-1>=2)
				{
					ans.eb(i-2);
					for (int j=i-1;j<=i+l-1;j+=3) ans.eb(j);
				}
				else rev(i-1),rev(i+l-1);
			}
			else
			{
				if (i-1>=4)
				{
					ans.eb(i-2);
					ans.eb(i-4);
					for (int j=i-3;j<=i+l-1;j+=3) ans.eb(j);
				}
				else rev(i-1),rev(i+l-1);
			}
		}
		printf("%d\n",(int)ans.size());
		for (int i=(int)ans.size()-1;i>=0;i--) printf("%d ",(fg?n-ans[i]+1:ans[i]));
		printf("\n");
	}
	return 0;
}
//sol