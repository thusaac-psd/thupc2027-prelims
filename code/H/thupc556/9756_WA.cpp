#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int N=2e6+5;
const ll inf=1e18+5;

int n;
ll a[N];
vector<int>e[N];

ll mxv[N][3],mnv[N][3],dm[N][3];
ll Ans,ans;
void update(int x,int ban){
	ll curmx[2]={0,0};
	ll curmn[2]={0,0};
	int i;
	for(i=0;i<3;i++){
		if(mxv[x][i]!=ban){
			curmx[0]=a[mxv[x][i]];
			break;
		}
	}
	i++;
	for(;i<3;i++){
		if(mxv[x][i]!=ban){
			curmx[1]=a[mxv[x][i]];
			break;
		}
	}
	for(i=0;i<3;i++){
		if(mnv[x][i]!=ban){
			curmn[0]=a[mnv[x][i]];
			break;
		}
	}
	i++;
	for(;i<3;i++){
		if(mnv[x][i]!=ban){
			curmn[1]=a[mnv[x][i]];
			break;
		}
	}
	dm[x][0]=curmn[1]+curmx[1];
	a[x]=a[x]-dm[x][0];
	dm[x][1]=min(max(0ll,a[x]),curmx[0]-curmx[1])+max(min(0ll,a[x]),curmn[0]-curmn[1]);
	a[x]=a[x]-dm[x][1];
	dm[x][2]=curmx[0]-curmn[0];	
	ans=ans+dm[x][2];
}

void remove(int x){
	ans=ans-dm[x][2];
	a[x]=a[x]+dm[x][0]+dm[x][1];	
}

void calc_0(int x,int fa){
	for(int y:e[x]){
		if(y==fa) continue;
		calc_0(y,x);
		ll cur=y;
		for(int k=0;k<3;k++){
			if(a[cur]<a[mnv[x][k]])
				swap(cur,mnv[x][k]);
		}
		for(int k=0;k<3;k++){
			if(a[cur]>a[mxv[x][k]])
				swap(cur,mxv[x][k]);
		}
	}
	update(x,0);
	//cout<<x<<" "<<ans<<endl;
}
void calc_1(int x,int fa){
	for(int y:e[x]){
		if(y==fa) continue;
		ans-=(a[x]>0ll?a[x]:-a[x]);
		remove(x);
		update(x,y);
		remove(y);
		ll lasv[2][3]={{mnv[y][0],mnv[y][1],mnv[y][2]},
						{mxv[y][0],mxv[y][1],mxv[y][2]}};
		ll cur=x;
		for(int k=0;k<3;k++){
			if(a[cur]<a[mnv[y][k]])
				swap(cur,mnv[y][k]);
		}
		for(int k=0;k<3;k++){
			if(a[cur]>a[mxv[y][k]])
				swap(cur,mxv[y][k]);
		}
		update(y,0);
		ans+=(a[y]>0ll?a[y]:-a[y]);
		Ans=min(Ans,ans);
		calc_1(y,x);
		ans-=(a[y]>0ll?a[y]:-a[y]);
		remove(y);
		for(int k=0;k<3;k++)
			mnv[y][k]=lasv[0][k];
		for(int k=0;k<3;k++)
			mxv[y][k]=lasv[1][k];
		update(y,0);
		remove(x);
		update(x,0);
		ans+=(a[x]>0ll?a[x]:-a[x]);
	}
}

void init(){
	Ans=ans=0;
	for(int i=1;i<=n;i++)
		e[i].clear();
	for(int i=1;i<=n;i++){
		mxv[i][0]=mxv[i][1]=mxv[i][2]=0;
		mnv[i][0]=mnv[i][1]=mnv[i][2]=0;
		dm[i][0]=dm[i][1]=dm[i][2]=0;
	}
}

void work(){
	scanf("%d",&n);
	init();
	for(int i=1;i<=n;i++)
		scanf("%lld",&a[i]);
	//cout<<1<<endl;
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		e[y].push_back(x);
		e[x].push_back(y);
	}
	calc_0(1,0);
	ans+=(a[1]>0ll?a[1]:-a[1]);
	//cout<<ans<<endl;
	Ans=ans;
	calc_1(1,0);
	printf("%lld\n",Ans);
}

signed main(){
	int T;
	scanf("%d",&T);
	while(T--) work();
	return 0;
}
/*
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

1
4
0 1 1 1
1 2
1 3
1 4
*/