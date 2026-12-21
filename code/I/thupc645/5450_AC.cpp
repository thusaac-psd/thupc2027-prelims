#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using lll=__int128;
ll xa,ya,xb,yb,xc,yc,ua,va,ub,vb,uc,vc;
lll cal(ll ax,ll ay,ll bx,ll by){
	return (lll)ax*by-(lll)ay*bx;
}
int main(){
	ios::sync_with_stdio(0); cin.tie(0);
	int t; cin>>t;
	while(t--){
		cin>>xa>>ya>>xb>>yb>>xc>>yc>>ua>>va>>ub>>vb>>uc>>vc;
		ll ax=xb-xa,ay=yb-ya,bx=xc-xa,by=yc-ya;
		ll cx=ub-ua,cy=vb-va,dx=uc-ua,dy=vc-va;
		lll px[]={ax,-bx,bx-ax,ax,bx-ax,-bx};
		lll py[]={ay,-by,by-ay,ay,by-ay,-by};
		lll qx[]={bx,-ax,bx,ax-bx,-ax,ax-bx};
		lll qy[]={by,-ay,by,ay-by,-ay,ay-by};
		bool ch=0;
		for(int i=0;i<6&&!ch;i++){
			if(px[i]==cx&&py[i]==cy&&qx[i]==dx&&qy[i]==dy){
				lll now=cal(ax,ay,bx,by);
				lll vx=(lll)ua-xa,vy=(lll)va-ya;
				lll an=cal((ll)vx,(ll)vy,bx,by);
				lll bn=cal(ax,ay,(ll)vx,(ll)vy);
				if(an%now==0&&bn%now==0){
					lll r=(an/now-bn/now)%3;
					if(r<0) r+=3;
					if(r==0) ch=1;
				}
			}
		}
		if(ch) puts("Yes");
		else puts("No");
	}
	return 0;
}
