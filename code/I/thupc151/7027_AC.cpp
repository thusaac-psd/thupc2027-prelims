#include<iostream>
#include<array>
using namespace std;
using l=long long;
struct p{
	l x,y;
};
p operator-(p a,p b){
	return{
		a.x-b.x,a.y-b.y
	};
}
l c(p a,p b){
	return a.x*b.y-a.y*b.x;
}
bool u(p v){
	return ((v.x==1||v.x==-1)&&(v.y==0||v.y==-v.x))
		||(v.x==0&&(v.y==1||v.y==-1));
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int t;
	cin>>t;
	while(t--){
		array<p,3>a,b;
		for(int i=0;i<3;i++) cin>>a[i].x>>a[i].y;
		for(int i=0;i<3;i++) cin>>b[i].x>>b[i].y;
		p e=a[1]-a[0],f=a[2]-a[0];
		l d=c(e,f);
		bool k=true;
		for(int i=0;i<3;i++){
			p m=b[i]-a[0];
			l x=c(m,f),y=c(e,m);
			if(x%d||y%d){
				k=false;
				break;
			}
			b[i]={x/d,y/d};
			if((b[i].x%3-b[i].y%3-(i==1)+(i==2))%3)k=false;
		}
		if(k)for(int i=0;i<3;i++){
			if(!u(b[i]-b[(i+1)%3]))k=false;
			 
		}
		cout<<(k?"Yes\n":"No\n");
	}
    return 0;
}