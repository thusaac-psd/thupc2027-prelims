#include<bits/stdc++.h>
using namespace std;
namespace cs{
	#define LL long long
	#define fir first
	#define sec second
	typedef pair<int,int> PII;
	const int N=2e5;
	const int INF=2e9;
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
				if(ox1*oy2-oy1*ox2==0||(dx*oy2-dy*ox2)%(ox1*oy2-oy1*ox2)!=0){
					done=0;
					continue;
				}
				k1=(dx*oy2-dy*ox2)/(ox1*oy2-oy1*ox2);
				if(ox2==0||(dx-k1*ox1)%ox2!=0){
					done=0;
					continue;
				}
				k2=(dx-k1*ox1)/ox2;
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
