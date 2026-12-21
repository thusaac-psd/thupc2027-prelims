/*
.......
.......
..#....
.......
...##..
.......

.......
.......
..##...
.......
....#..
.......

.......
.......
.##....
.......
...#...
.......

*/
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128_t li;
ll t,a[3],b[3],c[3],d[3];
inline bool chk(){
	for(int i=1;i<3;++i) if(a[i]-a[0]!=c[i]-c[0]||b[i]-b[0]!=d[i]-d[0]) return 0;
	ll u=c[0]-a[0],v=d[0]-b[0],A=a[1]-a[0],B=b[1]-b[0],C=a[2]-a[0],D=b[2]-b[0];
	/*
Ax+Cy=u,Bx+Dy=v,x=y mod 2
(BC-AD)y=Bu-Av
(AD-BC)x=Du-Cv
	*/
	return (B*(li)u-A*(li)v)%(B*(li)C-A*(li)D)==0&&(D*(li)u-C*(li)v)%(A*(li)D-B*(li)C)==0&&((B*(li)u-A*(li)v)/(B*(li)C-A*(li)D)-(D*(li)u-C*(li)v)/(A*(li)D-B*(li)C))%3==0;
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		for(int i=0;i<3;++i) cin>>a[i]>>b[i];
		for(int i=0;i<3;++i) cin>>c[i]>>d[i];
		if(chk()) cout<<"Yes\n";
		else{
			a[0]=a[1]+a[2]-a[0],b[0]=b[1]+b[2]-b[0];
			if(chk()) cout<<"Yes\n";
			else{
				a[1]=a[0]+a[2]-a[1],b[1]=b[0]+b[2]-b[1];
				if(chk()) cout<<"Yes\n";
				else{
					a[2]=a[0]+a[1]-a[2],b[2]=b[0]+b[1]-b[2];
					if(chk()) cout<<"Yes\n";
					else{
						a[0]=a[1]+a[2]-a[0],b[0]=b[1]+b[2]-b[0];
						if(chk()) cout<<"Yes\n";
						else{
							a[1]=a[0]+a[2]-a[1],b[1]=b[0]+b[2]-b[1];
							if(chk()) cout<<"Yes\n";
							else cout<<"No\n";
						}
					}
				}
			}
		}
	}
	return 0;
}