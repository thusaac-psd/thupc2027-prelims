#include<bits/stdc++.h>
using namespace std;
namespace cs{
	#define LL long long
	#define fir first
	#define sec second
	typedef pair<int,int> PII;
	const int N=2e5;
	const int INF=2e9;
	LL gcd(LL x,LL y){
		if(x<0) x=-x;
		if(y<0) y=-y;
		while(y){
			x%=y;
			swap(x,y);
		}
		return x;
	}
	int T;
	LL ox1,oy1,ox2,oy2,k1,k2,dx,dy;
	struct idk{
		LL x,y,u,v;
	}a[5],b[5];
	inline void flip(idk* c,int t){
		c[t].x=c[1].x+c[2].x+c[3].x-2*c[t].x;
		c[t].y=c[1].y+c[2].y+c[3].y-2*c[t].y;
	}
	int done;
	inline void Init(){
		done=0;
	}
	int main(){
		ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
		cin>>T;
		while(T--){
			Init();
			for(int i=1;i<=3;i++){
				cin>>a[i].x>>a[i].y;
			}
			for(int i=1;i<=3;i++){
				cin>>a[i].u>>a[i].v;
			}
			for(int caseid=0;caseid<6;flip(a,caseid%3+1),caseid++){
//				printf("c:%d\n",caseid);
				done=1;
				for(int i=1;i<=3;i++){
					b[i]=a[i];
				}
				flip(b,1);
				ox2=b[1].x-a[1].x;
				oy2=b[1].y-a[1].y;
				flip(b,2);
				flip(b,3);
				flip(b,1);
				flip(b,2);
				flip(b,3);
				ox1=b[1].x-a[1].x;
				oy1=b[1].y-a[1].y;
				dx=a[1].u-a[1].x;
				dy=a[1].v-a[1].y;
				for(int i=1;i<=3;i++){
					if(a[i].x+dx!=a[i].u||a[i].y+dy!=a[i].v){
						done=0;
						break;
					}
				}
				if(!done) continue;
//				printf("ox1:%lld oy1:%lld ox2:%lld oy2:%lld dx:%lld dy:%lld\n",ox1,oy1,ox2,oy2,dx,dy);
				if(ox1*oy2-oy1*ox2==0){
					if(dx*oy2-dy*ox2!=0){
						done=0;
						continue;
					}
					if(dx%gcd(ox1,ox2)!=0){
						done=0;
						continue;
					}
					done=1;
				}
				else{
					if((dx*oy2-dy*ox2)%(ox1*oy2-oy1*ox2)!=0){
						done=0;
						continue;
					}
					k1=(dx*oy2-dy*ox2)/(ox1*oy2-oy1*ox2);
					if(ox2==0){
						if(dx-k1*ox1!=0){
							done=0;
							continue;
						}
						k2=0;
					}
					else{
						if((dx-k1*ox1)%ox2!=0){
							done=0;
							continue;
						}
						k2=(dx-k1*ox1)/ox2;
					}
				}
				for(int i=1;i<=3;i++){
					if(a[i].x+k1*ox1+k2*ox2!=a[i].u||a[i].y+k1*oy1+k2*oy2!=a[i].v){
						done=0;
						break;
					}
				}
				if(done) break;
			}
			cout<<(done?"Yes\n":"No\n");
		}
		return 0;
	}
}
int main(){
	cs::main();
	return 0;
}
/*
input:
1
1 0 0 1 2 1
1 2 0 1 2 1
output:
Yes
*/