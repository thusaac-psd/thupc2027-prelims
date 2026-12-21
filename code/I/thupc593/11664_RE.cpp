#include<bits/stdc++.h>
using namespace std;
struct mm{
	int x,y;
}a[4],b[4];
pair<int,int> get(mm a,mm b){
	return {a.x-b.x,a.y-b.y};
}
long long getjuli(mm a,mm b){
	return (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y);
}
bool cmp(mm x,mm y){
	if(x.y==y.y){
		return x.x<y.x;
	}
	return x.y>y.y;
}
long long exgcd(long long a,long long b,long long &x,long long &y){
	if(b==0){
		x=1;
		y=0;
		return a;
	}
	long long g=exgcd(b,a%b,x,y);
	long long xx=x,yy=y;
	x=yy;
	y=xx-(a/b)*yy;
	return g;
}
int main(){
	int t;
	cin>>t;
	while(t--){
	for(int i=1;i<=3;i++){
		cin>>a[i].x>>a[i].y;
	}
	for(int i=1;i<=3;i++){
		cin>>b[i].x>>b[i].y;
	}
	if(get(a[1],a[2])==get(b[1],b[2])&&get(a[2],a[3])==get(b[2],b[3])&&get(a[1],a[3])==get(b[1],b[3])){//直接平移得到 （可能是这里） 
		;
	}else{
		int mui,muj=-1;
		for(int i=1;i<=3;i++){
			for(int j=1;j<=3;j++){
				if(i==j)continue;
				if(get(a[i],a[j])==get(b[i],b[j])){
					mui=i;
					muj=j;
					break;
				}
			}
			if(muj!=-1){
				break;
			}
		}
		int muk=0;
		for(int i=1;i<=3;i++){
			if(i!=muj&&i!=mui)muk=i;
		}
		if(muj!=-1){
			if(getjuli(a[muk],a[mui])==getjuli(b[muk],b[muj])&&getjuli(a[muk],a[muj])==getjuli(b[muk],b[mui])){//反转+平移得到 （也可能是这里） 
				b[muk].x=b[mui].x+b[muj].x-b[muk].x;
				b[muk].y=b[mui].y+b[muj].y-b[muk].y;
			}else{
				cout<<"No\n";
				continue;
			}
		}else{//不全等 
			cout<<"No\n";
			continue;
		}
	}
	if(get(a[1],a[2])==get(b[1],b[2])&&get(a[2],a[3])==get(b[2],b[3])&&get(a[1],a[3])==get(b[1],b[3])){//看看还是不是平移 
		;
	}else{
		cout<<"No\n";
		continue;
	}
	long long c1=a[1].x-a[2].x,c2=a[1].y-a[2].y;
	long long d1=a[2].x-a[3].x,d2=a[2].y-a[3].y;
	long long e1=a[1].x-a[3].x,e2=a[1].y-a[3].y;
	long long xi1=d1*c2-d2*c1,xi2=e1*c2-e2*c1,ans=(b[1].x-a[1].x)*c2-(b[1].y-a[1].y)*c1;
	long long x,y,z;
	long long g=exgcd(xi1,xi2,x,y);
	if(ans%g==0){
		z=y*(ans/g);
		y=x*(ans/g);
		x=((b[1].x-a[1].x)-y-z)/c1;
		cout<<x<<' '<<y<<' '<<z<<endl;
		if((xi2-xi1)%3!=0||(x+y+z)%3==0){
			cout<<"Yes\n";
		} else{
			cout<<"No\n";
		}
	}else cout<<"No\n";
}
	return 0;
}//
