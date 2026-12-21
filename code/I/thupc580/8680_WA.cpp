#include<bits/stdc++.h>
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define R(i,a,b) for(int i=(a);i>=(b);i--)
#define int long long 
using namespace std;
int T,a1,b1,a2,b2,a3,b3,u1,v1,u2,v2,u3,v3,a,b,c,d,det,fa[730];
vector<array<int,9>> M;
int enc(int P[2][3]){int c=0;F(i,0,1)F(j,0,2)c=c*3+P[i][j];return c;}
void dec(int c,int P[2][3]){R(i,1,0)R(j,2,0)P[i][j]=c%3,c/=3;}
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
void uni(int x,int y){x=find(x),y=find(y);if(x!=y)fa[x]=y;}
void init(){
	set<array<int,9>> vis;
	queue<array<int,9>> q;
	array<int,9> I={1,0,0,0,1,0,0,0,1};
	vis.insert(I),q.push(I);
	int N[3][3][3]={
		{{2,0,0},{1,1,0},{1,0,1}},
		{{1,1,0},{0,2,0},{0,1,1}},
		{{1,0,1},{0,1,1},{0,0,2}}
	};
	while(!q.empty()){
		auto cur=q.front();q.pop();
		int C[3][3],idx=0;
		F(i,0,2)F(j,0,2) C[i][j]=cur[idx++];
		F(o,0,2){
			int D[3][3];
			F(i,0,2)F(j,0,2){
				D[i][j]=0;
				F(k,0,2) D[i][j]=(D[i][j]+C[i][k]*N[o][k][j])%3;
			}array<int,9> nd;idx=0;
			F(i,0,2)F(j,0,2) nd[idx++]=D[i][j];
			if(!vis.count(nd)) vis.insert(nd),q.push(nd);
		}
	}for(auto v:vis) M.push_back(v);
	F(i,0,728) fa[i]=i;
	F(i,0,728){
		int P[2][3];
		dec(i,P);
		for(auto mv:M){
			int D[3][3],idx=0;
			F(x,0,2)F(y,0,2) D[x][y]=mv[idx++];
			int Q[2][3];
			F(x,0,1)F(y,0,2){
				int s=0;
				F(k,0,2) s=(s+P[x][k]*D[k][y])%3;
				Q[x][y]=s;
			}uni(i,enc(Q));
		}
	}
}bool in(int x,int y){int dx=x-a1,dy=y-b1,X=dx*d-dy*b,Y=a*dy-c*dx;return X%det==0&&Y%det==0;}
void solve(){
	cin>>a1>>b1>>a2>>b2>>a3>>b3;
	cin>>u1>>v1>>u2>>v2>>u3>>v3;
	a=a2-a1,b=a3-a1,c=b2-b1,d=b3-b1,det=a*d-b*c;
	if(!in(u1,v1)||!in(u2,v2)||!in(u3,v3)){cout<<"No\n";return;}
	int s1=det,s2=(u2-u1)*(v3-v1)-(v2-v1)*(u3-u1);
	if(s1<0) s1=-s1;
	if(s2<0) s2=-s2;
	if(s1!=s2){cout<<"No\n";return;}
	int P[2][3]={{((a1%3)+3)%3,((a2%3)+3)%3,((a3%3)+3)%3},{((b1%3)+3)%3,((b2%3)+3)%3,((b3%3)+3)%3}};
	int Q[2][3]={{((u1%3)+3)%3,((u2%3)+3)%3,((u3%3)+3)%3},{((v1%3)+3)%3,((v2%3)+3)%3,((v3%3)+3)%3}};
	if(find(enc(P))==find(enc(Q)))cout<<"Yes\n";
	else cout<<"No\n";
}signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	init();
	cin>>T;while(T--)solve();
	return 0;
}