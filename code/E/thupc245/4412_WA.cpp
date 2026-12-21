#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
const int N = 1e5+5;

int n,m;
vector<pii> vec;
int arr[N];
int u,c;
int vc[N];

inline int bud(int ind,int x,int y){
	if (x == y){
		return x;
	}
	int mid = (x+y)>>1;
	int ml = bud(ind<<1,x,mid), mr = bud(ind<<1|1,mid+1,y);
	if ((ml+1 != x || mr != y) && (ml+1 != y))	vec.push_back({ml+1,mr});
	return mid;
}

signed main(){
	scanf("%d",&n);
	vec.push_back({1,bud(1,1,n)});
	m = vec.size();
	printf("%d\n",m);
	for(auto i:vec){
		printf("%d %d\n",i.first,i.second);
	}
	fflush(stdout);
	for(int i=1;i<=m;i++){
		scanf("%1d",&u);
		if (u){
			c++;
			vc[vec[i-1].first]++, vc[vec[i-1].second+1]--;
		}
	}
	for(int i=1;i<=n;i++){
		vc[i] += vc[i-1];
		if (vc[i] == c)	printf("%d\n",i);
	}
	fflush(stdout);
	return 0;
}