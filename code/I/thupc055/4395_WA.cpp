#include <bits/stdc++.h>
#define int long long
using namespace std;
#define y1 feifjiejfief
int t;
int x1,y1,x2,y2,x3,y3;
int x4,y4,x5,y5,x6,y6;
signed main(){
	cin>>t;
	while(t--){
		cin>>x1>>y1;
		cin>>x2>>y2;
		cin>>x3>>y3;
		cin>>x4>>y4;
		cin>>x5>>y5;
		cin>>x6>>y6;
		int dif=0;
		if(x5-x4==x2-x1&&x6-x4==x3-x1&&y5-y4==y2-y1&&y6-y4==y3-y1);
		else if(x4-x6==x2-x1&&x5-x6==x3-x1&&y4-y6==y2-y1&&y5-y6==y3-y1) dif=1;
		else if(x6-x5==x2-x1&&x4-x5==x3-x1&&y6-y5==y2-y1&&y4-y5==y3-y1) dif=2;
		else{
			x1=x2+x3-x1;
			y1=y2+y3-y1;
			dif=-1;
		}
		if(dif!=-1);
		else if(x5-x4==x2-x1&&x6-x4==x3-x1&&y5-y4==y2-y1&&y6-y4==y3-y1) dif=0;
		else if(x4-x6==x2-x1&&x5-x6==x3-x1&&y4-y6==y2-y1&&y5-y6==y3-y1) dif=1;
		else if(x6-x5==x2-x1&&x4-x5==x3-x1&&y6-y5==y2-y1&&y4-y5==y3-y1) dif=2;
		else{
			cout<<"No\n";
			continue;
		}
		int dx=x4-x1,dy=y4-y1;
		x2-=x1;y2-=y1;
		x1=x3-x1;
		y1=y3-y1;
		int D=x1*y2-x2*y1;
		int DA=dx*y2-dy*x2;
		int DB=x1*dy-x2*dx;
		if(DA%D==0&&DB%D==0){
			DA/=D;DB/=D;
			DA=(DA%3+3)%3;
			DB=(DB%3+3)%3;
			if((DA-DB+3)%3==dif) cout<<"Yes\n";
			else cout<<"No\n";
		}else cout<<"No\n";
	}
	return 0;
}