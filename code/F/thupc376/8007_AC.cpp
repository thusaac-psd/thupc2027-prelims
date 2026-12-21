#include<bits/stdc++.h>
#define int long long
using namespace std;const int N=2e5+5,M=65;
int n,m=60,S,a[N],cnt[M][M],need[M];vector<int> pos[M][M],us[M][M];
struct OPT{int x,y,z;};vector<OPT> ans;
inline void opt(int x,int y,int z=0){ans.emplace_back(OPT{x,y,z});}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int _T;cin>>_T;
	while(_T--){
		cin>>n,S=0;
		for(int i=1;i<=n;i++)cin>>a[i],S+=a[i];
		bool flag=1;
		for(int i=1;i<=n;i++)flag&=(!(S%a[i]));
		if(!flag){cout<<"No\n";continue;}
		memset(cnt,0,sizeof(cnt));
		for(int i=0;i<=m;i++)for(int j=0;j<=m;j++)pos[i][j].clear(),us[i][j].clear();
		for(int i=1;i<=n;i++){
			int v=S/a[i],c2=0,c3=0;
			while(!(v%2))c2++,v/=2;
			while(!(v%3))c3++,v/=3;
			if(v!=1){flag=0;break;}
			cnt[c2][c3]++,pos[c2][c3].emplace_back(i);
		}
		if(!flag){cout<<"No\n";continue;}
		ans.clear();
		for(int i=m;i>=1;i--){
			memset(need,0,sizeof(need));
			for(int j=0;j<=m;j++){
				if(j)need[j]=need[j-1]*3;
				if(need[j]>n){flag=0;break;}
				int c=min(need[j],(int)pos[i][j].size());need[j]-=c;
				for(int k=0;k<c;k++)us[i][j].emplace_back(pos[i][j].back()),pos[i][j].pop_back();
				if(pos[i][j].size()&1)need[j]++;
			}
			if(!flag||need[m]){flag=0;break;}
			if(!i)break;
			vector<int> P;
			for(int j=m;j>=0;j--){
				if(pos[i][j].size()&1)pos[i][j].emplace_back(P.back()),P.pop_back();
				sort(pos[i][j].begin(),pos[i][j].end());
				for(int k=0;k<(int)pos[i][j].size();k+=2)
					opt(pos[i][j][k],pos[i][j][k+1]),pos[i-1][j].emplace_back(pos[i][j][k]);
				if(!j)break;
				for(int x:us[i][j])P.emplace_back(x);
				sort(P.begin(),P.end());vector<int> _P;
				for(int k=0;k<(int)P.size();k+=3)opt(P[k],P[k+1],P[k+2]),_P.emplace_back(P[k]);
				P=_P;
			}
		}
		if(!flag){cout<<"No\n";continue;}
		for(int i=m;i>=1;i--){
			if(pos[0][i].size()%3){flag=0;break;}
			sort(pos[0][i].begin(),pos[0][i].end());
			for(int k=0;k<(int)pos[0][i].size();k+=3)
				opt(pos[0][i][k],pos[0][i][k+1],pos[0][i][k+2]),pos[0][i-1].emplace_back(pos[0][i][k]);
		}
		if(!flag||pos[0][0].size()!=1){cout<<"No\n";continue;}
		cout<<"Yes\n"<<ans.size()<<"\n";
		for(OPT x:ans){
			if(!x.z)cout<<"2 "<<x.x<<" "<<x.y<<"\n";
			else cout<<"3 "<<x.x<<" "<<x.y<<" "<<x.z<<"\n";
		}
	}
	return 0;
}