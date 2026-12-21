#include<bits/stdc++.h>
#define LL long long 
#define pb push_back
#define pop pop_back
#define ci const int 
using namespace std;
const int N=2e5+15;
vector<LL>V[66][66];
vector<LL>ans[N];
LL n,a[N],S,len,rem[N],QAQ;
inline LL get(LL S,LL &x,LL &y){
	x=0,y=0;
	while(S%2==0) x++,S/=2;
	while(S%3==0) y++,S/=3;
	if(S!=1) QAQ=1;
	return S;
}
LL clc(int le){
	LL p=N;
	for(LL i:ans[le]) p=min(p,i);
	return p;
}
void move2(LL x,LL y,LL p){
	if(p==0) return ;
	if(y<0 || x<0) QAQ=1;
	if(QAQ==1) return ;
	while(V[x][y].size()<2){
		move2(x-1,y,1);
		if(QAQ==1) return ;
	}
	int o=V[x][y].size();
	++len;
	ans[len].pb(V[x][y][o-2]);
	ans[len].pb(V[x][y][o-1]);
	V[x+1][y].pb(clc(len));
	V[x][y].pop();
	V[x][y].pop();
	move2(x,y,p-1);
}
void move3(LL x,LL y,LL p){
//	printf("%lld %lld %lld\n",x,y,p);
	if(p==0) return ;
	if(y<0 || x<0) QAQ=1;
	if(QAQ==1) return ;
	while(V[x][y].size()<3){
		move3(x,y-1,1);
		if(QAQ==1) return ;
	}
	int o=V[x][y].size();
	++len;
	ans[len].pb(V[x][y][o-3]);
	ans[len].pb(V[x][y][o-2]);
	ans[len].pb(V[x][y][o-1]);
	V[x][y+1].pb(clc(len));
	V[x][y].pop();
	V[x][y].pop();
	V[x][y].pop();
	move3(x,y,p-1);
}
void sol(LL i,LL j){
	if(QAQ==1) return ;
	if(V[i][j].size()%2==1) move3(i,j-1,1);
	move2(i,j,V[i][j].size()/2);
}
void Sol(){
	scanf("%lld",&n);
	LL P=0;
	for(int i=1; i<=n; ++i) scanf("%lld",&a[i]),P=__gcd(P,a[i]);
	S=0;
	for(int i=1; i<=n; ++i) a[i]/=P,S+=a[i];
	QAQ=0;
	LL xx=0,yy=0,Xmx=0,Ymx=0;
	LL qaq=get(S,Xmx,Ymx);
	if(qaq!=1){
		printf("No\n");
		return ;
	}
	len=0;
	for(int i=1; i<=n; ++i){
		qaq=get(a[i],xx,yy);
		if(xx>Xmx || yy>Ymx || qaq!=1){
			printf("No\n");
			return ;
		}
	}
	for(int i=0; i<=Xmx+1; ++i){
		for(int j=0; j<=Ymx+1; ++j){
			V[i][j].clear();
			V[i][j].shrink_to_fit();
		}
	}
	for(int i=1; i<=n; ++i){
		qaq=get(a[i],xx,yy);
		V[xx][yy].pb(i);
	}
//	for(int i=0; i<=Xmx; ++i){
//		for(int j=0; j<=Ymx; ++j){
//			printf("%d ",V[i][j].size());
//		}
//		printf("\n");
//	}
	for(int i=0; i<Xmx; ++i){
		for(int j=Ymx; j>=0; --j){
			sol(i,j);
		}
	}
	if(V[Xmx][Ymx].size()==0) move3(Xmx,Ymx-1,1);
	if(QAQ==1){
		printf("No\n");
		for(int i=1; i<=len; ++i) ans[i].clear(),ans[i].shrink_to_fit();
		return ;
	}
	printf("Yes\n");
	printf("%lld\n",len);
	for(int i=1; i<=len; ++i){
		printf("%lld ",ans[i].size());
		sort(ans[i].begin(),ans[i].end());
		for(int j=0; j<ans[i].size(); ++j) printf("%lld ",ans[i][j]);
		printf("\n");
		ans[i].clear(),ans[i].shrink_to_fit();
	}
}
int main(){
//	freopen("1.out","w",stdout);
	int T=0;
	scanf("%d",&T);
	while(T--) Sol();
}