#include<bits/stdc++.h>
#define int long long
using namespace std;
struct node{
	int x,y;
	int id;
}a[5],b[5],tmp[5];
int T;
bool cmp(node x,node y){
	if(x.x!=y.x) return x.x<y.x;
	return x.y<y.y;
}
void exgcd(int a,int b,int& x,int & y){
	if(b==0){
		x=1,y=0;
		return;
	}
	exgcd(b,a%b,y,x);
	y-=a/b*x;
}
int change(int x,int y){
	return (x+y+2)%3+1;
}
signed main(){
	ios::sync_with_stdio(0); cin.tie(nullptr);
	cin>>T;
	while(T--){
		cin>>a[1].x>>a[1].y>>a[2].x>>a[2].y>>a[3].x>>a[3].y;
		cin>>b[1].x>>b[1].y>>b[2].x>>b[2].y>>b[3].x>>b[3].y;
		a[4].x=a[2].x+a[3].x-a[1].x; a[4].y=a[2].y+a[3].y-a[1].y;
		a[1].id=1,a[2].id=2,a[3].id=3,a[4].id=4;
		//确定平四的形状。钦定平四的顶点顺序是x升序
		sort(a+1,a+5,cmp);
//		cout<<"a:\n";
//		for(int i=1;i<=4;++i) cout<<"("<<a[i].x<<","<<a[i].y<<","<<a[i].id<<"),";
//		cout<<"\n";
		bool flag=0;
		for(int i=1;i<=3;++i){
			tmp[1]=b[1],tmp[2]=b[2]; tmp[3]=b[3];
			tmp[4]=(node){tmp[1].x+tmp[2].x+tmp[3].x-2*tmp[i].x,tmp[1].y+tmp[2].y+tmp[3].y-2*tmp[i].y};
			tmp[1].id=1,tmp[2].id=2,tmp[3].id=3,tmp[4].id=4;
			sort(tmp+1,tmp+5,cmp);
			//查相似
			if((a[1].x-a[2].x)*(tmp[1].y-tmp[2].y)!=(tmp[1].x-tmp[2].x)*(a[1].y-a[2].y)) continue;
			if((a[1].x-a[3].x)*(tmp[1].y-tmp[3].y)!=(tmp[1].x-tmp[3].x)*(a[1].y-a[3].y)) continue;
			if((a[1].x-a[4].x)*(tmp[1].y-tmp[4].y)!=(tmp[1].x-tmp[4].x)*(a[1].y-a[4].y)) continue;
			//查全等
			if((a[1].x-a[2].x)*(a[1].x-a[2].x)+(a[1].y-a[2].y)*(a[1].y-a[2].y)!=(tmp[1].x-tmp[2].x)*(tmp[1].x-tmp[2].x)+(tmp[1].y-tmp[2].y)*(tmp[1].y-tmp[2].y)) continue;
//			cout<<"quandeng\n";
			//ok现在全等了。要a1能合法地走到tmp1
			int x,y,x_1,x_2,y_1,y_2,A,B;
			x=tmp[1].x-a[1].x; y=tmp[1].y-a[1].y;
			x_1=a[2].x-a[1].x; y_1=a[2].y-a[1].y;
			x_2=a[3].x-a[1].x; y_2=a[3].y-a[1].y;
			if(abs(x*y_1-x_1*y)%abs(x_2*y_1-x_1*y_2)!=0) continue;
			B=(x*y_1-x_1*y)/(x_2*y_1-x_1*y_2);
			if(x_1!=0){
				if(abs(x-B*x_2)%abs(x_1)!=0) continue;
				A=(x-B*x_2)/x_1;
			}
			else{
				if(abs(y-B*y_2)%abs(y_1)!=0) continue;
				A=(y-B*y_2)/y_1;
			}
//			cout<<"tmp:\n";
//			for(int i=1;i<=4;++i) cout<<"("<<tmp[i].x<<","<<tmp[i].y<<","<<tmp[i].id<<"),";
//			cout<<"\n";
//			cout<<"A B:"<<A<<" "<<B<<"\n";
//			//现在可以合法地走到了。判断新加的点是不是一样
			int inia[5],inib[5];  //原来的123现在是几号点
			if(inia[4]==1||inia[4]==4){
				if(inib[4]==2||inib[4]==3){
					continue;
				}
			}
			else{
				if(inib[4]==1||inib[4]==4) continue;
			}
			int xi;
			int val;
			for(int i=1;i<=4;++i){
				inia[a[i].id]=i; inib[tmp[i].id]=i;
			}
			if((a[1].x-a[2].x)*(a[inia[1]].y-a[inia[2]].y)==(a[1].y-a[2].y)*(a[inia[1]].x-a[inia[2]].x)||(a[1].x-a[2].x)*(a[inia[1]].y-a[inia[3]].y)==-(a[1].y-a[2].y)*(a[inia[1]].x-a[inia[3]].x)){
				xi=1;
			}
			else xi=-1;
			val=(A-B)*xi;  //转几次
			if(val) val%=3;
			else val=-((-val)%3);
//			cout<<"val="<<val<<"\n";
			if(inia[4]==inib[4]){
				bool ok=1;
				for(int i=1;i<=4;++i){
					if(tmp[i].id==4) continue;
					if(tmp[i].id!=change(a[i].id,val)){
						ok=0; break;
					}
				}
				if(!ok) continue;
			}
			else{
				bool ok=1;
				for(int i=1;i<=4;++i){
					if(tmp[i].id==4) continue;
					if(tmp[5-i].id==4){
						if(tmp[i].id!=change(a[5-i].id,val)){ok=0; break;}
					}
					else if(tmp[i].id!=change(a[i].id,val)){
						ok=0; break;
					}
				}
				if(!ok) continue;
			}
			flag=1;
		}
		if(flag) cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}