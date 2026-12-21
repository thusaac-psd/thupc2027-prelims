#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define vi vector<int>
#define psb push_back
const int N=2e5+1000,inf=1e18+100;
int n,a[N];
int ztgcd(int x,int y){
	if(y==0) return x;
	return __gcd(x,y);
}
int chk(int x){
	while(x%2==0) x/=2;
	while(x%3==0) x/=3;
	return (x!=1);
}
int mg2[66][66],mg3[66][66],nd[66][66];
int gt2(int x){
	int ret=0;
	while(x%2==0) ret++,x/=2;
	return ret;
}int gt3(int x){
	int ret=0;
	while(x%3==0) ret++,x/=3;
	return ret;
}priority_queue<pii >pq;
priority_queue<int,vi,greater<int> >w[66][66];
int alnd[66][66];
array<int,4>ans[N];
int anstot,T;
int cnd[66][66],val[66][66];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	val[0][0]=1;
	for(int i=0;i<=63;i++){
		for(int j=0;j<=63;j++){
			if(val[i][j]==0) continue;
			if(val[i][j]*2>inf) continue;
			val[i+1][j]=val[i][j]*2;
			if(val[i][j]*3>inf) continue;
			val[i][j+1]=val[i][j]*3;
		}
	}
	cin>>T;
	while(T--){
		cin>>n;
		int sum=0,g=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sum=sum+a[i];
			g=ztgcd(a[i],g);
		}
		sum=sum/g;
		int flag=0;
		for(int i=1;i<=n;i++) a[i]=a[i]/g;
		for(int i=1;i<=n;i++){
			if(chk(a[i])){flag=1;break;}
		}if(flag||chk(sum)){
			cout<<"No\n";
			continue;
		}
		for(int i=1;i<=n;i++){
			nd[gt2(a[i])][gt3(a[i])]++;
		}pq.push(mkp(gt2(sum),-gt3(sum)));
		int lg2=gt2(sum),lg3=gt3(sum);
		for(int i=0;i<=lg2;i++){
			alnd[i][0]=nd[i][0];
			cnd[i][0]=nd[i][0]*val[i][0];
			for(int j=1;j<=lg3;j++){
//				cerr<<nd[i][j]<<" ";
				alnd[i][j]=alnd[i][j-1]+nd[i][j];
				cnd[i][j]=cnd[i][j-1]+nd[i][j]*val[i][j];
			}
//			cerr<<"\n";
		}cnd[lg2][lg3]-=sum;
//		cerr<<"------\n";
		while(!pq.empty()){
//			if(pq.size()>n){
//				cerr<<pq.size()<<"??\n";
//				while(!pq.empty()) cerr<<pq.top().F<<" "<<-pq.top().S<<"??\n",pq.pop(); 
//				return 1;
//			}
			int x=pq.top().F,y=-pq.top().S;
//			cerr<<x<<" "<<y<<"??\n";
			pq.pop();
		
			if(nd[x][y]){
				nd[x][y]--;
				for(int j=y;j<=lg3;j++) alnd[x][j]--; 
				continue;
			}
			else{
				if(alnd[x][y]){
//					cerr<<"/3 ::\n";
					pq.push(mkp(x,-(y-1)));
					pq.push(mkp(x,-(y-1)));
					pq.push(mkp(x,-(y-1)));
					mg3[x][y-1]++;
					cnd[x][y-1]-=val[x][y];
					
					
				}else{
						int chks=0;
						for(int i=x-1;i>=0;i--){
							chks=chks+cnd[i][y];
						}
//						cerr<<chk<<"???\n";
						if(chks-val[x][y]<0){
							flag=1;break;
						}
//					cerr<<"/2 ::\n";
					if(x==0){
						flag=1;break;
					}
					pq.push(mkp(x-1,-y));
					pq.push(mkp(x-1,-y));
					mg2[x-1][y]++;
					for(int j=y;j<=lg3;j++) cnd[x][j]+=val[x][y];
					for(int j=y;j<=lg3;j++) cnd[x-1][j]-=val[x][y];
				}
			}
		}
		if(flag==1){
			cout<<"No\n";
			while(!pq.empty()) pq.pop();
			for(int i=0;i<=lg2;i++){
				for(int j=0;j<=lg3;j++){
					mg2[i][j]=mg3[i][j]=nd[i][j]=alnd[i][j]=cnd[i][j]=0;
				}
			}continue;
		}
		
		for(int i=1;i<=n;i++){
			w[gt2(a[i])][gt3(a[i])].push(i);
		}
		for(int i=0;i<=lg2;i++){
			for(int j=0;j<=lg3;j++){
				if(w[i][j].size()){
					while(mg2[i][j]--&&w[i][j].size()>=2){
						int x=w[i][j].top();w[i][j].pop();
						int y=w[i][j].top();w[i][j].pop();
						ans[++anstot]={2,x,y,0};
						w[i+1][j].push(x);
					}while(mg3[i][j]--&&w[i][j].size()>=3){
						int x=w[i][j].top();w[i][j].pop();
						int y=w[i][j].top();w[i][j].pop();
						int z=w[i][j].top();w[i][j].pop();
						ans[++anstot]={3,x,y,z};
						w[i][j+1].push(x);
					}
				}
			}
		}w[lg2][lg3].pop();
		cout<<"Yes\n";
		cout<<anstot<<"\n";
		for(int i=1;i<=anstot;i++){
			cout<<ans[i][0]<<" ";
			for(int j=1;j<=ans[i][0];j++) cout<<ans[i][j]<<" ";
			cout<<"\n";
		}
		while(!pq.empty()) pq.pop();
		anstot=0;
		for(int i=0;i<=lg2;i++){
			for(int j=0;j<=lg3;j++){
//				if(w[i][j].size()) return 1;
				mg2[i][j]=mg3[i][j]=nd[i][j]=alnd[i][j]=cnd[i][j]=0;
			}
		}
	}
	
	return 0;
}
/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

2
8
1 1 1 2 2 2 3 6
6
1 1 1 1 2 6
*/