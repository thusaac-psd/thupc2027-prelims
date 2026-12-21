#include<bits/stdc++.h>
using namespace std;
inline __int128 read(){
	char c=getchar();
	__int128 ans=0,ng=1;
	while(!isdigit(c)&&c!='-')c=getchar();
	if(c=='-')ng=-1,c=getchar();
	while(isdigit(c))ans=ans*10+c-'0',c=getchar();
	return ans*ng;
}
__int128 ans=0;
void chk(__int128 x1,__int128 y1,__int128 x2,__int128 y2,__int128 x3,__int128 y3,__int128 u1,__int128 v1,__int128 u2,__int128 v2,__int128 u3,__int128 v3){
	if(u1-x1!=u2-x2||u1-x1!=u3-x3)return;
	if(v1-y1!=v2-y2||v1-y1!=v3-y3)return;
	__int128 dx=x3-x1,dy=y3-y1;
	dx*=3,dy*=3;
	__int128 tx=x3-x1+x2-x1,ty=y3-y1+y2-y1;
	__int128 sx=u1-x1,sy=v1-y1;
	if((sx*dy-sy*dx)%(tx*dy-ty*dx))return;
	if((sx*ty-sy*tx)%(tx*dy-ty*dx))return;
	ans=1;
}
signed main(){
	__int128 t=read();
	while(t--){
		ans=0;
		__int128 x1=read(),y1=read(),x2=read(),y2=read(),x3=read(),y3=read();
		__int128 u1=read(),v1=read(),u2=read(),v2=read(),u3=read(),v3=read();
		for(__int128 i=1;i<=6;i++){
			chk(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
			x1=x2+x3-x1,y1=y2+y3-y1;
			chk(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
			x2=x1+x3-x2,y2=y1+y3-y2;
		}
		if(ans)cout<<"Yes"<<endl;
		else cout<<"No"<<endl; 
	}
	return 0;
}