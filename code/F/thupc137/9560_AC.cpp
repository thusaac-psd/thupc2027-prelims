#include<bits/stdc++.h>
using namespace std;
#define int long long
const int inf=1e18;
map<int, pair<int,int> > mp;
int pw2[105],pw3[105],n,a[200005],b[105][105],c[105][105],tmp[105];
struct ANS {
	int x,y,op;
} ans[10000005];
int ansc;
vector<int> id[105][105];
void ATRI() {
	cin>>n;
	int g=0, sm=0;
	for(int i=1; i<=n; i++) cin>>a[i], g=__gcd(g,a[i]);
	for(int i=1; i<=n; i++) a[i]/=g, sm+=a[i];
	if(!mp.count(sm)) return cout<<"No\n",void();
	int xl=mp[sm].first, yl=mp[sm].second;
	memset(b,0,sizeof b);
	for(int i=1; i<=n; i++) {
		if(!mp.count(a[i])) return cout<<"No\n",void();
		else {
			auto tmp=mp[a[i]];
			if(tmp.first>xl || tmp.second>yl) return cout<<"No\n",void();
			b[tmp.first][tmp.second]++;
		}
	}
	memset(c,0,sizeof c);
	c[xl][yl]=1;
	// for(int i=0; i<=xl; i++) {
	// 	for(int j=0; j<=yl; j++) {
	// 		cout<<b[i][j]<<' ';
	// 	}
	// 	cout<<'\n';
	// }
	ansc=0;
	int fl=0;
	auto add=[&](int xx, int yy, int zz, int op) {
		if(zz) {
			if(xx<0 || yy<0) fl=1;
			while(zz--) ans[++ansc]={xx,yy,op};
		}
	};
	for(int i=0; i<=min(xl,yl); i++) {
		int x=xl-i, y=yl-i;
		for(int j=0; j<x; j++) {
			tmp[j]=(max(0ll,b[j][y]-c[j][y])+1)/2;
			c[j][y]+=2*tmp[j], c[j+1][y]-=tmp[j];
		}
		for(int j=x-1; j>=0; j--) add(j,y,tmp[j],2);
		for(int j=0; j<y; j++) {
			tmp[j]=(max(0ll,b[x][j]-c[x][j])+2)/3;
			c[x][j]+=3*tmp[j], c[x][j+1]-=tmp[j];
		}
		for(int j=y-1; j>=0; j--) add(x,j,tmp[j],3);
		if(c[x][y]<b[x][y]) return cout<<"No\n",void();
		int fl=0;
		c[x-1][y-1]+=6*(c[x][y]-b[x][y]);
		add(x,y-1,(c[x][y]-b[x][y]),3), add(x-1,y-1,3*(c[x][y]-b[x][y]),2);
		for(int j=0; j<x; j++) {
			c[j][y-1]+=3*(c[j][y]-b[j][y]);
			add(j,y-1,(c[j][y]-b[j][y]),3);
		}
		for(int j=0; j<y; j++) {
			c[x-1][j]+=2*(c[x][j]-b[x][j]);
			add(x-1,j,(c[x][j]-b[x][j]),2);
		}
		if(fl) return cout<<"No\n",void();
		// for(int i=0; i<=xl; i++) {
		// 	for(int j=0; j<=yl; j++) {
		// 		cout<<c[i][j]<<' ';
		// 	}
		// 	cout<<'\n';
		// }
	}

	// 输出方案
	cout<<"Yes\n";
	reverse(ans+1,ans+1+ansc);
	for(int i=0; i<=xl; i++)
		for(int j=0; j<=yl; j++)
			id[i][j].clear();
	for(int i=1; i<=n; i++) id[mp[a[i]].first][mp[a[i]].second].push_back(i);
	cout<<ansc<<'\n';
	for(int i=1; i<=ansc; i++) {
		cout<<ans[i].op<<' ';
		int mi=inf;
		for(int j=1; j<=ans[i].op; j++) {
			mi=min(mi,id[ans[i].x][ans[i].y].back());
			cout<<id[ans[i].x][ans[i].y].back()<<' ';
			id[ans[i].x][ans[i].y].pop_back();
		}
		if(ans[i].op==2) id[ans[i].x+1][ans[i].y].push_back(mi);
		else id[ans[i].x][ans[i].y+1].push_back(mi);
		cout<<'\n';
	}
}
signed main() {
	pw2[0]=1;
	for(int i=1; i<=60; i++) pw2[i]=pw2[i-1]*2;
	pw3[0]=1;
	for(int i=1; i<=38; i++) pw3[i]=pw3[i-1]*3;
	for(int i=0; i<=60; i++)
		for(int j=0; j<=38; j++)
			if((__int128)pw2[i]*pw3[j]<=inf)
				mp[pw2[i]*pw3[j]]={i,j};
	ios::sync_with_stdio(0), cin.tie(0);
	int T;
	cin>>T;
	while(T--) ATRI();
	return 0;
}