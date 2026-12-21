#include<bits/stdc++.h>
#define ll long long
using namespace std;
int t,p[3];
struct node{
	ll x,y;
	ll operator *(const node &xx)const{
		return x*xx.y-y*xx.x;
	}
	bool operator ==(const node &xx)const{
		return (x==xx.x&&y==xx.y);
	}
}a[3],b[3];
int main(){
	cin>>t;
	while(t--){
		for(int i=0;i<3;i++){
			scanf("%lld%lld",&a[i].x,&a[i].y);
		}
		for(int i=0;i<3;i++){
			scanf("%lld%lld",&b[i].x,&b[i].y);
		}
		p[0]=0,p[1]=1,p[2]=2;
		bool ok=0;
		for(int s=1;s<=6&&!ok;s++){
			node v={b[p[0]].x-a[0].x,b[p[0]].y-a[0].y};
			if(v==(node){b[p[1]].x-a[1].x,b[p[1]].y-a[1].y}&&v==(node){b[p[2]].x-a[2].x,b[p[2]].y-a[2].y}){
				node n1={a[1].x-a[0].x,a[1].y-a[0].y},n2={a[2].x-a[0].x,a[2].y-a[0].y};
					//cout<<n1*n2<<" "<<v*n2<<" "<<v*n1<<" "<<s<<endl;
				if(n1*n2&&(v*n2)%(n1*n2)==0&&(v*n1)%(n2*n1)==0&&(s==1||s==4||s==5)){
					int m=(((v*n2)/(n1*n2)-(v*n1)/(n2*n1))%3+3)%3;
					//cout<<m<<endl;
					if((m==0&&s==1)||(m==1&&s==4)||(m==2&&s==5)){
						ok=1;
						break;
					}
				}
			}
			ll xx=a[0].x,yy=a[0].y;
			a[0].x=a[1].x+a[2].x-a[0].x,a[0].y=a[1].y+a[2].y-a[0].y;
			v={b[p[0]].x-a[0].x,b[p[0]].y-a[0].y};
			if(v==(node){b[p[1]].x-a[1].x,b[p[1]].y-a[1].y}&&v==(node){b[p[2]].x-a[2].x,b[p[2]].y-a[2].y}){
				node n1={a[1].x-a[0].x,a[1].y-a[0].y},n2={a[2].x-a[0].x,a[2].y-a[0].y};
				if(n1*n2&&(v*n2)%(n1*n2)==0&&(v*n1)%(n2*n1)==0){
					int m=(((v*n2)/(n1*n2)-(v*n1)/(n2*n1))%3+3)%3;
					if((m==0&&s==1)||(m==1&&s==4)||(m==2&&s==5)){
						ok=1;
						break;
					}
				}
			}
			a[0].x=xx,a[0].y=yy;
			next_permutation(p,p+3);
		}
		if(ok) puts("Yes");
		else puts("No");
	}
	return 0;
}