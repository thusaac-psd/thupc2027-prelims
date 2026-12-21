#include<bits/stdc++.h> 
using namespace std;
namespace MYQ{
	const long long N=500005;
	long long t,n;
	long long ct[100][100];
	long long a[N],s,gc;
	basic_string<long long>b[100][100];
	vector<pair<pair<long long,long long>,long long> >ans;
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
					b[i][j].clear(),ct[i][j]=0;
			long long ff=0,xx,yy,mx=0,my=0;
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
					b[x][y].push_back(i);
			}
			ct[xx][yy]=1;
			if(ff==1||xx<mx||yy<my){
				printf("No\n");
				continue;
			}
			for(long long i=mx;i>=0;i--){
				long long ss=0;
				for(long long j=0;j<=my;j++){
					ss+=(1ll<<j)*(b[i][j].size()-ct[i][j]);
				}
				for(long long j=my;j>0;j--){
					ss-=(1ll<<j)*(b[i][j].size()-ct[i][j]);
					long long xx=(ss<=0?0:(ss>>j)+(ss%(1ll<<j)>0));
					if(xx+b[i][j].size()>ct[i][j]){
						ff=1;
						break;
					}
					ct[i][j]-=xx;
					ct[i][j-1]+=xx*2;
					ss-=xx*(1ll<<j);
					for(long long k=1;k<=xx;k++)
						ans.push_back(make_pair(make_pair(i,j-1),2));
				}
				if(ct[i][0]<b[i][0].size())
					ff=1;
				if(ff==1)
					break;
				for(long long j=0;j<=my;j++){
//					printf("%lld %lld %lld\n",i,j,ct[i][j]);
					ct[i][j]-=b[i][j].size();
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
			printf("Yes\n%lld\n",ans.size());
			for(pair<pair<long long,long long>,long long> i:ans){
				long long x=i.first.first;
				long long y=i.first.second;
				long long z=i.second;
				if(z==2){
					if(b[x][y].size()<2)
						assert(0);
					long long xx=b[x][y][b[x][y].size()-2],yy=b[x][y][b[x][y].size()-1];
					if(xx>yy)
						swap(xx,yy);
					b[x][y].pop_back();
					b[x][y].pop_back();
					printf("2 %lld %lld\n",xx,yy);
					b[x][y+1].push_back(xx);
				}
				else{
					if(b[x][y].size()<3)
						assert(0);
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
			for(long long i=0;i<=95;i++)
				for(long long j=0;j<=95;j++)
					if((i!=xx||j!=yy)&&b[i][j].size()!=0)
						assert(0);
		}
		return 0;
	}
}
int main(){
	MYQ::main();
	return 0;
}