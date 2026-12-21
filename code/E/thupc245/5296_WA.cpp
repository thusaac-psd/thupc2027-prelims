#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
const int N = 1e5+5;

int n,m;
vector<pii> vec;
int arr[N];
int u,c;
int vc[N];

signed main(){
	scanf("%d",&n);
	if (n == 2)	vec.push_back({2,2});
	else if (n == 3)	vec.push_back({2,2}), vec.push_back({3,3});
	else{
		vec.push_back({2,3});
		for(int i=3;i+2<=n;i+=2){
			vec.push_back({i,i+2});
		}
		if (vec.back().second < n){
			vec.push_back({vec.back().second,n});
		}
	}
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
		}else{
			vc[vec[i-1].first]--, vc[vec[i-1].second+1]++;
		}
	}
	for(int i=1;i<=n;i++){
		vc[i] += vc[i-1];
		if (vc[i] == c)	printf("%d",i);
	}
	fflush(stdout);
	return 0;
}