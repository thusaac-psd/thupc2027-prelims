#include<bits/stdc++.h>
using namespace std;
#define LL long long
const int xn=2e6+5;int T,s,a[xn],ax[xn],bx[xn*2],cx[xn*2];LL ans;
template<typename T>inline void read(T &n){
	T w=1;n=0;char ch=getchar();
	while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
	while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
	n*=w;
}
LL dfs(int x,int y){
	LL k1=abs(a[x]);
	for(int g=ax[x];g;g=bx[g])if(cx[g]!=y){
		LL ki=dfs(cx[g],x)+abs(a[x]-a[cx[g]]);ans=max(ans,ki+k1),k1=max(k1,ki);
	}
	return k1;
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	read(T);
	while(T--){
		read(s);for(int g=1;g<=s;g++)read(a[g]),ax[g]=0;
		for(int g=1;g<s;g++){
			int o,i;read(o),read(i),bx[g*2-1]=ax[o],ax[o]=g*2-1,cx[g*2-1]=i,bx[g*2]=ax[i],ax[i]=g*2,cx[g*2]=o;
		}
		ans=abs(a[1])*2,dfs(1,0),cout<<ans/2<<'\n';
	}
	return 0;
}