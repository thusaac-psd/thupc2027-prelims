#include<bits/stdc++.h>
#include<cassert>
using namespace std;
#define ll long long
const int N=200005;
ll gcd(ll a,ll b){
	if(b==0) return a;
	return gcd(b,a%b);
}
int n;
ll a[N];
ll num[105][105],backup[105][105];
//<2^60 3^38
struct node{
	int _2,_3;
	node(int x=0,int y=0){
		_2=x,_3=y;
	}
};
node get(ll x){
	int _2=0,_3=0;
	while(x%2==0){
		x>>=1;
		++_2;
	}
	while(x%3==0){
		x/=3;
		++_3;
	}
	if(x!=1) return node(-1,-1);
	else return node(_2,_3);
}
node xy[N];
queue<int> id[105][105];
struct CMD{
	int d,a,b,c;
	void print(){
		if(d==2) printf("2 %d %d\n",a,b);
		else printf("3 %d %d %d\n",a,b,c);
	}
}cmd[N];
int TOTAL;
void my_main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
	ll GCD=a[1];
	for(int i=2;i<=n;i++) GCD=gcd(a[i],GCD);
	ll sum=0;
	for(int i=1;i<=n;i++) {
		a[i]/=GCD;
		sum+=a[i];
		xy[i]=get(a[i]);
		if(xy[i]._2==-1 && xy[i]._3==-1){
			printf("No\n");
			return;
		}
	}
	node tmp=get(sum);
	if(tmp._2==-1 && tmp._3==-1){
		printf("No\n");
		return;
	}
	int mx2=tmp._2,mx3=tmp._3;
	for(int i=0;i<=mx2+2;++i)
		for(int j=0;j<=mx3+2;++j){
			while(!id[i][j].empty()) id[i][j].pop();
			num[i][j]=backup[i][j]=0;
		}
	for(int i=1;i<=n;i++){
		int x=xy[i]._2,y=xy[i]._3;
		++num[x][y];
		id[x][y].push(i);
		// printf("ADD 2^%d 3^%d\n",xy[i]._2,xy[i]._3);
	}
	for(int i=0;i<=mx2;i++)
		for(int j=0;j<=mx3;j++)
			backup[i][j]=num[i][j];
	num[mx2][mx3]--;
	for(int i=0;i<=mx2;++i){
		ll need=0;
		for(int j=mx3;j>=0;--j){
			// printf("i=%d j=%d need=%d\n",i,j,need);
			if(num[i][j]>=need){
				num[i][j]-=need;
				need=0;
			}
			else{
				need-=num[i][j];
				num[i][j]=0;
				need*=3;
				continue;
			}
			if(num[i][j]>=2){
				num[i+1][j]+=num[i][j]/2;
				num[i][j]%=2;
			}
			if(num[i][j]==0) continue;
			need+=3;
			num[i][j]=0;
			num[i+1][j]++;
		}
		if(need!=0){
			printf("No\n");
			return;
		}
	}

	printf("Yes\n");
	TOTAL=0;
	for(int i=0;i<=mx2+2;i++)
		for(int j=0;j<=mx3+2;j++)
			num[i][j]=backup[i][j];
	num[mx2][mx3]--;
	for(int i=0;i<=mx2;++i){
		// printf("I=%d----------\n",i);
		// for(int j=0;j<=mx3;j++) printf("%lld ",num[i][j]); 
			// printf("\n");
		ll need=0;
		for(int j=mx3;j>=0;--j){
			// printf("i=%d j=%d need=%d\n",i,j,need);
			if(num[i][j]>=need){//can pay
				// int cur_need=need;
				for(int k=j;k<=mx3;k++){
					// printf("Now 2^%d 3^%d need=%d num=%lld\n",i,k,need,num[i][k]);
					int tot_op=need/3;
					while(tot_op--){
						int i1=id[i][k].front(); id[i][k].pop();
						int i2=id[i][k].front(); id[i][k].pop();
						int i3=id[i][k].front(); id[i][k].pop();
						int xx=min(min(i1,i2),i3);
						int yy=max(max(i1,i2),i3);
						i2=i1+i2+i3-xx-yy;
						i1=xx;
						i3=yy;
						cmd[++TOTAL]=CMD{3,i1,i2,i3};
						// printf("3 %d %d %d\n",i1,i2,i3);
						id[i][k+1].push(i1);
						num[i][k]-=3;
						num[i][k+1]++;
					}

					need=num[i][k+1];
					// printf("*******Now need=%d\n",need);
					if(need==2){
						++k;
						int i1=id[i][k].front(); id[i][k].pop();
						int i2=id[i][k].front(); id[i][k].pop();
						if(i1>i2) swap(i1,i2);
						cmd[++TOTAL]=CMD{2,i1,i2,0};
						// printf("2 %d %d\n",i1,i2);
						id[i+1][k].push(i1);
						num[i][k]-=2;
						num[i+1][k]++;
						break;
					}
					if(need==1) 
						{
														return;
						}
				}


				// num[i][j]-=cur_need;
				need=0;
			}
			else{//cannot pay
				need-=num[i][j];
				// num[i][j]=0;
				need*=3;
				continue;
			}
			if(num[i][j]>=2){
				int tot_op=num[i][j]/2;
				for(int k=1;k<=tot_op;k++){
					int i1=id[i][j].front(); id[i][j].pop();
					int i2=id[i][j].front(); id[i][j].pop();
					if(i1>i2) swap(i1,i2);
					cmd[++TOTAL]=CMD{2,i1,i2,0};
					// printf("2 %d %d\n",i1,i2);
					id[i+1][j].push(i1);
				}
				num[i+1][j]+=num[i][j]/2;
				num[i][j]%=2;
			}
			if(num[i][j]==0) continue;//no need
			need+=3;
			// num[i][j]=0;
			// num[i+1][j]++;
		}
	}
	printf("%d\n",TOTAL);
	for(int i=1;i<=TOTAL;i++){
		cmd[i].print();
	}
	for(int i=0;i<=mx2+2;++i)
		for(int j=0;j<=mx3+2;++j){
			while(!id[i][j].empty()) id[i][j].pop();
			num[i][j]=backup[i][j]=0;
		}
}
int main(){
	int qwq;
	cin>>qwq;
	while(qwq--) my_main();
	return 0;
}