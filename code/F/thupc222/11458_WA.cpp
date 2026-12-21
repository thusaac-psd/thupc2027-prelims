#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e5+3;
int T,n,mx,my,pr[70][10],h[70];
ll a[N],s;
bool fl,f[70][10];
struct node{
	int p,q,x,y;
};
vector<int>b[70][70];
vector<vector<int>>ans;
vector<node>g[70];
void add(int t,int p,int q){
	int x=min(p,2),y=min(q,2);
	for(auto i:g[t])if(i.x==x&&i.y==y)return;
	g[t].push_back({p,q,x,y});
}
bool sol(){
	for(int t=mx+my;t;t--){
		for(int x=0;x<=mx;x++){
			g[x].clear();
			int y=t-x;
			if(y<0||y>my||!b[x][y].size()){
				add(x,0,0);
				continue;
			}
			int m=b[x][y].size();
			if(m==1)return 1;
			if(!x){
				if(m%3)return 1;
				add(x,0,m/3);
				continue;
			}
			if(!y){
				if(m%2)return 1;
				add(x,m/2,0);
				continue;
			}
			for(int k=0;k<10;k++){
				int q=k;
				if((m-3*q)%2||m<3*q)continue;
				add(x,(m-3*q)/2,q);
			}
			for(int k=0;k<10;k++){
				int q=m/3-k;
				if((m-3*q)%2||q<0)continue;
				add(x,(m-3*q)/2,q);
			}
			if(!g[x].size())return 1;
		}
		memset(f,0,sizeof f);
		for(int i=0;i<g[0].size();i++)f[0][i]=g[0][i].p+b[0][t-1].size()!=1;
		for(int x=0;x<mx;x++){
			int y=t-x-1;
			for(int i=0;i<g[x].size();i++){
				if(!f[x][i])continue;
				for(int j=0;j<g[x+1].size();j++){
					if(f[x+1][j]||t>1&&g[x][i].q+g[x+1][j].p+b[x][y].size()==1)continue;
					f[x+1][j]=1,pr[x+1][j]=i;
				}
			}
		}
		int k=-1;
		for(int i=0;i<g[mx].size();i++)if(f[mx][i]&&g[mx][i].q+b[mx][t-mx-1].size()!=1){
			k=i;
			break;
		}
		if(!~k)return 1;
		h[mx]=k;
		for(int i=mx;i;i--)h[i-1]=pr[i][h[i]];
		for(int x=0;x<=mx;x++){
			int y=t-x,p=g[x][h[x]].p,q=g[x][h[x]].q;
			if(y<0||y>my)continue;
			while(p--){
				ans.push_back({b[x][y].back()});
				b[x][y].pop_back();
				ans.back().push_back(b[x][y].back());
				b[x][y].pop_back();
				b[x-1][y].push_back(*min_element(ans.back().begin(),ans.back().end()));
			}
			while(q--){
				ans.push_back({b[x][y].back()});
				b[x][y].pop_back();
				ans.back().push_back(b[x][y].back());
				b[x][y].pop_back();
				ans.back().push_back(b[x][y].back());
				b[x][y].pop_back();
				b[x][y-1].push_back(*min_element(ans.back().begin(),ans.back().end()));
			}
		}
	}
	return b[0][0].size()!=1;
}
int main(){
	cin.tie(0)->sync_with_stdio(0);
	cin>>T;
	while(T--){
		cin>>n;
		fl=s=mx=my=0;
		ans.clear();
		for(int i=0;i<70;i++)for(int j=0;j<70;j++)b[i][j].clear();
		for(int i=1;i<=n;i++){
			cin>>a[i];
			s+=a[i];
		}
		for(int i=1;i<=n;i++){
			ll t=s/a[i];
			int x=0,y=0;
			while(t%2==0)t/=2,x++;
			while(t%3==0)t/=3,y++;
			if(t>1){
				fl=1;
				break;
			}
			mx=max(mx,x),my=max(my,y);
			b[x][y].push_back(i);
		}
		if(fl||sol()){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n"<<ans.size()<<'\n';
		for(auto i:ans){
			cout<<i.size()<<' ';
			for(auto j:i)cout<<j<<' ';
			cout<<'\n';
		}
	}
}