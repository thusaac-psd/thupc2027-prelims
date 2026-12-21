#include<bits/stdc++.h> 
using namespace std;
namespace MYQ{
	const int N=200005;
	int t,n;
	long long ct[70][70];
	long long a[N],s,gc;
	basic_string<int>b[70][70];
	vector<pair<pair<int,int>,int> >ans;
	int main(){
		scanf("%d",&t);
		while(t--){
			ans.clear();
			scanf("%d",&n);
			s=0;
			for(int i=1;i<=n;i++)
				scanf("%lld",&a[i]),s+=a[i];
			gc=0;
			for(int i=1;i<=n;i++)
				gc=__gcd(gc,a[i]);
			for(int i=1;i<=n;i++)
				a[i]/=gc;
			s/=gc;
			for(int i=0;i<=65;i++)
				for(int j=0;j<=65;j++)
					b[i][j].clear(),ct[i][j]=0;
			int ff=0,xx,yy,mx=0,my=0;
			a[n+1]=s;
			for(int i=1;i<=n+1;i++){
				long long z=a[i];
				int x=0,y=0;
//				printf("%d %d %d\n",x,y,z);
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
			for(int i=mx;i>=0;i--){
				long long ss=0;
				for(int j=0;j<=my;j++){
					ss+=(1ll<<j)*(b[i][j].size()-ct[i][j]);
				}
				for(int j=my;j>0;j--){
					ss-=(1ll<<j)*(b[i][j].size()-ct[i][j]);
					long long xx=(ss<=0?0:(ss>>j)+(ss%((1ll<<j))>0));
					if(xx+b[i][j].size()>ct[i][j]){
						ff=1;
						break;
					}
					ct[i][j]-=xx;
					ct[i][j-1]+=xx*2;
					ss-=xx*(1ll<<j);
					for(int k=1;k<=xx;k++)
						ans.push_back(make_pair(make_pair(i,j-1),2));
				}
				if(ct[i][0]<b[i][0].size())
					ff=1;
				if(ff==1)
					break;
				for(int j=0;j<=my;j++){
//					printf("%d %d %d\n",i,j,ct[i][j]);
					ct[i][j]-=b[i][j].size();
					if(ct[i][j]>n){
						ff=1;
						break;
					}
					if(ct[i][j]>0){
						if(i==0){
							ff=1;
							break;
						}
						for(int k=1;k<=ct[i][j];k++)
							ans.push_back(make_pair(make_pair(i-1,j),3));
						ct[i-1][j]+=ct[i][j]*3;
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
			printf("Yes\n%d\n",ans.size());
			for(pair<pair<int,int>,int> i:ans){
				int x=i.first.first;
				int y=i.first.second;
				int z=i.second;
				if(z==2){
					int xx=b[x][y][b[x][y].size()-2],yy=b[x][y][b[x][y].size()-1];
					if(xx>yy)
						swap(xx,yy);
					b[x][y].pop_back();
					b[x][y].pop_back();
					printf("2 %d %d\n",xx,yy);
					b[x][y+1].push_back(xx);
				}
				else{
					int xx=b[x][y][b[x][y].size()-2],yy=b[x][y][b[x][y].size()-1],zz=b[x][y][b[x][y].size()-3];
					if(xx>yy)
						swap(xx,yy);
					if(zz<xx){
						swap(zz,yy);
						swap(xx,yy);
					}
					else
						if(zz<yy)
							swap(yy,zz);
					b[x][y].pop_back();
					b[x][y].pop_back();
					b[x][y].pop_back();
					printf("3 %d %d %d\n",xx,yy,zz);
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