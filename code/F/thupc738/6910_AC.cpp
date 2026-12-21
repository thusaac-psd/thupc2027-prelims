#include<bits/stdc++.h>
#define int long long
#define MP make_pair
#define GP pair<int,int> 
#define MT make_tuple
#define GT tuple<int,int,int>
#define CKE if(CHECK)
#define FRE if(FIL)
using namespace std;
const int CHECK=0,FIL=0;int read();
const int N=40,M=62,MX=200005;
int n,a[MX];GP e[MX];
int c[N+5][M+5],d[M+5];
set<int> v[N+5][M+5];
vector<GT> ret;
//x=3 y=2
signed main(){
	//ios::sync_with_stdio(false);
	//cin.tie(0);cout.tie(0);
	FRE freopen(".in","r",stdin);
	FRE freopen(".out","w",stdout);
	int T=read();while(T--){
		n=read();
		for(int i=1;i<=n;i++){
			a[i]=read();
			int x=0,y=0;
			while(a[i]%3==0) x++,a[i]/=3;
			while(a[i]%2==0) y++,a[i]/=2;
			e[i]=MP(x,y);
		}
		int Flg=1;
		for(int i=1;i<n;i++)
			Flg&=(a[i]==a[i+1]);
		if(!Flg){
			printf("No\n");
			continue;
		}
		for(int i=0;i<=N+1;i++)
			for(int j=0;j<=M+1;j++){
				c[i][j]=0;
				v[i][j].clear();
		}
		int hi=0;
		for(int i=1;i<=n;i++){
			c[e[i].first][e[i].second]++;
			v[e[i].first][e[i].second].insert(i);
			hi=max(hi,e[i].first);
		}
		Flg=0;ret.clear();
		for(int i=0;i<=N;i++){
		//	cout<<"solve "<<i<<'\n';
			if(i>=hi){
				int jhi=0;
				for(int j=0;j<=M;j++){
					d[j]=c[i][j];
					if(d[j]) jhi=j; 
				}
				int nls=ret.size();
				for(int j=0;j<=M;j++){
					if(j>=jhi && d[j]==1){
						Flg=1;break;}
					if(d[j]&1) break;
					while(d[j]){
						ret.emplace_back(MT(i,j,1));
						d[j]-=2;d[j+1]++;
					}
				}
			//	cout<<"ck "<<Flg<<'\n';
				if(Flg) break;
				while(ret.size()>nls) ret.pop_back();
			}
			int req=0,nf=1;
			for(int j=M;j>=0;j--){
			//	cout<<"cal "<<j<<'\n';
				if(req>n){nf=0;break;}
				if(c[i][j]<=req){
					req-=c[i][j];
					for(int _=0;_<req;_++)
						ret.emplace_back(MT(i,j-1,1));
			//	cout<<req<<'\n';
					req*=2;
					continue;
				}
				c[i][j]-=req;req=0;
				while(c[i][j]>0){
					c[i][j]-=3;c[i+1][j]++;
					ret.emplace_back(MT(i,j,0));
				}req=-c[i][j];
			//	cout<<req<<'\n';
				for(int _=0;_<req;_++)
					ret.emplace_back(MT(i,j-1,1));
				req*=2;
			}if(req) nf=0;
			if(!nf){Flg=0;break;}
		}
		if(!Flg){
			printf("No\n");
			continue;
		}
		printf("Yes\n%lld\n",(int)ret.size());
		sort(ret.begin(),ret.end());
		for(auto I:ret){
			int x=get<0>(I),y=get<1>(I),op=get<2>(I);
			//cout<<x<<' '<<y<<' '<<op<<'\n'; 
			if(op==1){
				int pa=*v[x][y].begin();v[x][y].erase(pa);
				int pb=*v[x][y].begin();v[x][y].erase(pb);
				printf("2 %lld %lld\n",pa,pb);
				v[x][y+1].insert(pa);
			}else{
				int pa=*v[x][y].begin();v[x][y].erase(pa);
				int pb=*v[x][y].begin();v[x][y].erase(pb);
				int pc=*v[x][y].begin();v[x][y].erase(pc);
				printf("3 %lld %lld %lld\n",pa,pb,pc);
				v[x+1][y].insert(pa);
			}
		}
	}
	return 0;
}
int read(){
	int Ca=0;char Cr=' ';int Cf=1;
	while(Cr<'0' || Cr>'9'){Cr=getchar();if(Cr=='-'){Cf=-1;}}
	while(Cr>='0' && Cr<='9'){Ca=Ca*10+Cr-48;Cr=getchar();}
	return Ca*Cf;
}
