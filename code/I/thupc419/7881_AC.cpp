#include<bits/stdc++.h>
#define int __int128 
#define pii pair<int,int>
using namespace std;
inline int read(){
	int x=0,y=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') y=-1;
		ch=getchar(); 
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch^48);
		ch=getchar();
	} 
	return x*y;
}
struct Point{
	int x,y;
}P[4],Q[4]; 
Point operator +(const Point &A,const Point &B){
	return {A.x+B.x,A.y+B.y};
}
Point operator -(const Point &A,const Point &B){
	return {A.x-B.x,A.y-B.y};
}
bool operator ==(const Point &A,const Point &B){
	return (A.x==B.x&&A.y==B.y);
}
bool operator !=(const Point &A,const Point &B){
	return (A.x!=B.x||A.y!=B.y);
}
inline int mod(int x){
	return (x%3+3)%3;
}
inline bool check(Point d){
	int a1=(P[2]-P[1]).x;
	int b1=(P[3]-P[1]).x;
	int c1=d.x;
	int a2=(P[2]-P[1]).y;
	int b2=(P[3]-P[1]).y;
	int c2=d.y;
	if((c1*b2-c2*b1)%(a1*b2-a2*b1)!=0) return false;
	int x=(c1*b2-c2*b1)/(a1*b2-a2*b1);
	if(b1!=0){
		if((c1-a1*x)%b1!=0) return false;
		int y=(c1-a1*x)/b1;
		return (mod(x)==mod(y));
	}else if(b2!=0){
		if((c2-a2*x)%b2!=0) return false;
		int y=(c2-a2*x)/b2;
		return (mod(x)==mod(y));
	}
	return false;
}
void solve(){
	for(int i=1;i<=3;i++){
		P[i].x=read();
		P[i].y=read();
	}
	for(int i=1;i<=3;i++){
		Q[i].x=read();
		Q[i].y=read();
	}
	for(int k=0;k<=3;k++){
		if(k==1) P[1]=P[2]+P[3]-P[1];
		else if(k==2) P[2]=P[1]+P[3]-P[2];
		else if(k==3) P[3]=P[1]+P[2]-P[3];
		for(int j=0;j<=3;j++){
			if(j==1) P[1]=P[2]+P[3]-P[1];
			else if(j==2) P[2]=P[1]+P[3]-P[2];
			else if(j==3) P[3]=P[1]+P[2]-P[3];
			for(int i=0;i<=3;i++){
				if(i==1) P[1]=P[2]+P[3]-P[1];
				else if(i==2) P[2]=P[1]+P[3]-P[2];
				else if(i==3) P[3]=P[1]+P[2]-P[3];
				Point d=Q[1]-P[1];
				bool flag=1;
				for(int w=1;w<=3;w++){
					if((Q[w]-P[w])!=d){
						flag=0;
						break;
					}
				}
				if(flag&&check(d)){
					puts("Yes");
					return; 
				}
				if(i==1) P[1]=P[2]+P[3]-P[1];
				else if(i==2) P[2]=P[1]+P[3]-P[2];
				else if(i==3) P[3]=P[1]+P[2]-P[3];
			} 
			if(j==1) P[1]=P[2]+P[3]-P[1];
			else if(j==2) P[2]=P[1]+P[3]-P[2];
			else if(j==3) P[3]=P[1]+P[2]-P[3];
		} 
		if(k==1) P[1]=P[2]+P[3]-P[1];
		else if(k==2) P[2]=P[1]+P[3]-P[2];
		else if(k==3) P[3]=P[1]+P[2]-P[3];
	}
	puts("No");
	return;
} 
signed main(){
	int T=read();
	while(T--) solve();
	return 0;
}