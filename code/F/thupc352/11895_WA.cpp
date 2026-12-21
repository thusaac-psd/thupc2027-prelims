#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int T=1;
int n,a[N],s,tot;
struct node{
	int id;
	vector<int> cz;
}ans[N];
void solve(){
	cin>>n;
	s=0,tot=0;
	for(int i(1);i<=n;++i){
		ans[i].cz.clear();
		cin>>a[i];
		s+=a[i];
	}
	int _s=s,p=0,q=0,m;
	while(_s%2==0) _s/=2,++p;
	while(_s%3==0) _s/=3,++q;
	m=_s;
	vector<vector<int> >cnt(p+1,vector<int>(q+1,0));
	vector<vector<int> >f(p+1,vector<int>(q+1,0));
	vector<vector<vector<int> > >ids(p+1,vector<vector<int>>(q+1));
	int fa=1;
	for(int i(1);i<=n;++i){
		int _a=a[i],_p=0,_q=0;
		while(_a%2==0) _a/=2,++_p;
		while(_a%3==0) _a/=3,++_q;
		if(_a!=m||_p>p||_q>q){fa=0;break;}
		++cnt[_p][_q],ids[_p][_q].push_back(i);
	}
	if(!fa){
		cout<<"No\n";
		return;
	}
	f=cnt;
	for(int t(0);t<=p+q;++t){
		if(!fa) break;
		for(int x(0);x<=p;++x){
			if(!fa) break;
			int y=t-x,idx=0;
			if(y>q||y<0) continue;
			if(x==p&&y==q) continue;
			int res=f[x][y];
			if(res==0) continue;
			if(res==1){fa=0;break;}
			int m2=0,m3=0;
			if(x>=p&&y>=q){fa=0;break;}
			else if(x>=p){
				if(res%3){fa=0;break;}
				m3=res/3;
			}else if(y>=q){
				if(res%2){fa=0;break;}
				m2=res/2;
			}else{
				int mn=res%2,mx=res/3;
				while((mx%2)!=(res%2)) --mx;
				if(mx<mn){fa=0;break;}
				int x1=(res-mn*3)/2,y1=mn,x2=(res-mx*3)/2,y2=mx;
				int addx=max(f[x+1][y]+x1,f[x][y+1]+y1);
				int addy=max(f[x+1][y]+x2,f[x][y+1]+y2);
				if(addx>addy) m2=x2,m3=y2;
				else m2=x1,m3=y1;
			}
			for(int i(1);i<=m2;++i){
				int fi=ids[x][y][idx++],se=ids[x][y][idx++];
				if(fi>se) swap(fi,se);
				ans[++tot].id=2;
				ans[tot].cz.push_back(fi);
				ans[tot].cz.push_back(se);
				ids[x+1][y].push_back(fi);
				++f[x+1][y];
			}
			for(int i(1);i<=m3;++i){
				int fi=ids[x][y][idx++],se=ids[x][y][idx++],th=ids[x][y][idx++];
				ans[++tot].id=3;
				if(fi>th) swap(fi,th);
				if(se>th) swap(se,th);
				if(fi>se) swap(fi,se);
				ans[tot].cz.push_back(fi);
				ans[tot].cz.push_back(se);
				ans[tot].cz.push_back(th);
				ids[x][y+1].push_back(fi);
				++f[x][y+1];
			}
		}
	}
	if(fa==0||f[p][q]!=1){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n"<<tot<<"\n";
	for(int i(1);i<=tot;++i){
		cout<<ans[i].id<<" ";
		for(int j:ans[i].cz){
			cout<<j<<" ";
		}
		cout<<"\n";
	}
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--) solve();
	return 0;
}
