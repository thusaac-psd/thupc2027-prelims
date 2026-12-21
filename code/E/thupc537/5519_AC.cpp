#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<string>
#define mn 400005
using namespace std;
int n,m,k,f[20][mn],p,to[mn],l,r,nw,tp,fl[mn],fr[mn],pl,op,rt[mn],pp;
int vis[mn];
string s;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(m=1;m<n;m<<=1) p++;
	for(int i=0;i<=m;i++) to[i]=i+1;
	for(int i=1;i<=m+1;i++) rt[i]=i-1;
	for(int i=1;i<p;i++){
		pl=(1<<(i-1));
		nw=1;
		while(1){
			for(int j=1;j<=pl;j++){
				f[i][nw]=0;
				nw++;
			}
			for(int j=1;j<=pl;j++){
				f[i][nw]=1;
				nw++;
			}
			for(int j=1;j<=pl;j++){
				f[i][nw]=1;
				nw++;
			}
			for(int j=1;j<=pl;j++){
				f[i][nw]=0;
				nw++;
			}
			if(nw>m) break;
		}
	}
	for(int i=m/2+1;i<=m;i++) f[p][i]=1;
	nw=0;
	k=m-n;
	while(1){
		if(!k) break;
		k--;
		op=nw*4+2;
		to[rt[op]]=to[op];
		rt[to[op]]=rt[op];
		if(!k) break;
		k--;
		op++;
		to[rt[op]]=to[op];
		rt[to[op]]=rt[op];
		nw++;
	}
	for(int i=1;i<=p;i++){
		nw=0;
		pp=0;
		while(1){
			nw=to[nw];
			pp++;
			if((!l)&&(f[i][nw])) l=pp;
			if(l&&(!f[i][nw])){
				r=pp-1;
				tp++;
				fl[tp]=l;
				fr[tp]=r;
				l=r=0;
			}
			if(nw==(m+1)) break;
		}
	}
	for(int i=1;i<=tp;i++){
		cout<<fl[i]<<' '<<fr[i]<<endl;
	}
	cout.flush();
	cin>>s;
	s=' '+s;
	for(int i=1;i<=tp;i++){
		if(s[i]=='1'){
			vis[fl[i]]++;
			vis[fr[i]+1]--;
		}else{
			vis[1]++;
			vis[fl[i]]--;
			vis[fr[i]+1]++;
		}
	}
	for(int i=1;i<=n;i++){
		vis[i]+=vis[i-1];
		if(vis[i]==tp) cout<<i<<endl;
	}
	cout.flush();
	return 0;
}