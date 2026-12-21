#include<bits/stdc++.h> 
using namespace std;
namespace MYQ{
	const long long N=500005;
	long long t,n;
	long long ct[100][100],c[100][100];
	long long a[N],s,gc;
	basic_string<long long>b[100][100];
	vector<pair<pair<long long,long long>,long long> >ans,ams;
	int main(){
		scanf("%lld",&t);
		while(t--){
			ans.clear();
			scanf("%lld",&n);
			s=0;
			for(long long i=1;i<=n;i++)
				scanf("%lld",&a[i]),s+=a[i];
			gc=0;
			for(long long i=1;i<=n;i++)
				gc=__gcd(gc,a[i]);
			for(long long i=1;i<=n;i++)
				a[i]/=gc;
			s/=gc;
			for(long long i=0;i<=95;i++)
				for(long long j=0;j<=95;j++)
					b[i][j].clear(),ct[i][j]=0,c[i][j]=0;
			long long ff=0,xx=0,yy=0,mx=0,my=0;
			a[n+1]=s;
			for(long long i=1;i<=n+1;i++){
				long long z=a[i];
				long long x=0,y=0;
//				printf("%lld %lld %lld\n",x,y,z);
				while(z%3==0){
					z/=3;
					x++;
				}
				while(z%2==0){
					z/=2;
					y++;
				}
				if(z!=1){
					ff=1;
					break;
				}
				mx=max(x,mx);
				my=max(y,my);
				if(i==n+1)
					xx=x,yy=y;
				else
					b[x][y].push_back(i),c[x][y]++;
			}
			if(ff==1){
				printf("No\n");
				continue;
			}
			ct[xx][yy]=1;
			for(long long i=mx;i>=0;i--){
				long long ss=0;
				for(long long j=0;j<=my;j++){
					ss+=(1ll<<j)*(c[i][j]-ct[i][j]);
				}
				ams.clear();
				for(long long j=0;j<my;j++){
					long long xx=c[i][j]-ct[i][j];
					if(xx<=0)
						xx=0;
					else
						xx=(xx-1)/2+1;
					ct[i][j]+=xx*2;
					ct[i][j+1]-=xx;
					for(int ii=1;ii<=xx;ii++)
						ams.push_back(make_pair(make_pair(i,j),2));
				}
				if(c[i][my]>ct[i][my]){
					ff=1;
					break;
				}
				reverse(ams.begin(),ams.end());
				for(pair<pair<long long,long long>,long long> jj:ams)
					ans.push_back(jj);
//				for(long long j=my;j>0;j--){
//					ss-=(1ll<<j)*(c[i][j]-ct[i][j]);
//					if(ct[i][j]>n){
//						ff=1;
//						break;
//					}
//					long long xx=(ss<=0?0ll:ss/(1ll<<j)+(ss%(1ll<<j)>0));
//					if(xx+c[i][j]>ct[i][j]){
//						ff=1;
//						break;
//					}
//					ct[i][j]-=xx;
//					ct[i][j-1]+=xx*2;
//					ss-=xx*(1ll<<j);
//					for(long long k=1;k<=xx;k++)
//						ans.push_back(make_pair(make_pair(i,j-1),2));
//				}
//				if(ct[i][0]<c[i][0])
//					ff=1;
				if(ff==1)
					break;
				for(long long j=0;j<=my;j++){
//					printf("%lld %lld %lld\n",i,j,ct[i][j]);
					ct[i][j]-=c[i][j];
					if(ct[i][j]>n){
						ff=1;
						break;
					}
					if(ct[i][j]<0){
						ff=1;
						break;
					}
					if(ct[i][j]>0){
						if(i==0){
							ff=1;
							break;
						}
						for(long long k=1;k<=ct[i][j];k++)
							ans.push_back(make_pair(make_pair(i-1,j),3));
						ct[i-1][j]+=ct[i][j]*3;
						ct[i][j]=0;
					}
				}
				if(ff==1)
					break;
			}
			if(ff==1){
				printf("No\n");
				continue;
			}
			reverse(ans.begin(),ans.end());
			printf("Yes\n%lld\n",(long long)(ans.size()));
			for(pair<pair<long long,long long>,long long> i:ans){
				long long x=i.first.first;
				long long y=i.first.second;
				long long z=i.second;
				if(z==2){
					long long xx=b[x][y][b[x][y].size()-2],yy=b[x][y][b[x][y].size()-1];
					if(xx>yy)
						swap(xx,yy);
					b[x][y].pop_back();
					b[x][y].pop_back();
					printf("2 %lld %lld\n",xx,yy);
					b[x][y+1].push_back(xx);
				}
				else{
					long long xx=b[x][y][b[x][y].size()-2],yy=b[x][y][b[x][y].size()-1],zz=b[x][y][b[x][y].size()-3];
					if(xx>yy)
						swap(xx,yy);
					if(zz<yy)
						swap(yy,zz);
					if(xx>yy)
						swap(xx,yy);
					b[x][y].pop_back();
					b[x][y].pop_back();
					b[x][y].pop_back();
					printf("3 %lld %lld %lld\n",xx,yy,zz);
					b[x+1][y].push_back(xx);
				}
			}
		}
		return 0;
	}
}
int main(){
	MYQ::main();
	return 0;
}