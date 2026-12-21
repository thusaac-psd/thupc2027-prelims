#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,x1,x2,x3,yy1,y2,y3;
int u1,u2,u3,v1,v2,v3,a1,b1,a2,b2;
bool sol(int x,int y,int u,int v){
	int c1=u-x,c2=v-y;
	if((a1*c2-a2*c1)%(a1*b2-a2*b1)||(b1*c2-b2*c1)%(b1*a2-b2*a1))return 0;
	return 1;
}
struct vec{
	int x,y;
	bool operator<(const vec yy)const{
		return x!=yy.x?x<yy.x:y<yy.y;
	}
	bool operator == (const vec yy)const{
		return x==yy.x&&y==yy.y;
	}
};
signed main(){
	cin>>n;
	while(n--){
		cin>>x1>>yy1>>x2>>y2>>x3>>y3;
		cin>>u1>>v1>>u2>>v2>>u3>>v3;
		a1=x2-x1+x3-x1;
		b1=y2-yy1+y3-yy1;
		a2=x1-x2+x3-x2;
		b2=yy1-y2+y3-y2;
		if(!(sol(x1,yy1,u1,v1)&&sol(x2,y2,u2,v2)&&sol(x3,y3,u3,v3))){
			cout<<"No\n";
			continue;
		}
		vec a[7];
		a[1]={abs(x1-x2),abs(yy1-y2)};
		a[2]={abs(x1-x3),abs(yy1-y3)};
		a[3]={abs(x3-x2),abs(y3-y2)};
		a[4]={abs(u1-u2),abs(v1-v2)};
		a[5]={abs(u1-u3),abs(v1-v3)};
		a[6]={abs(u3-u2),abs(v3-v2)};
		sort(a+1,a+7);
		if(a[1]==a[2]&&a[3]==a[4]&&a[5]==a[6]){
			cout<<"Yes\n";
			continue;
		}else{
			cout<<"No\n";
			continue;
		}
		
		
		
	}
	return 0;
}
