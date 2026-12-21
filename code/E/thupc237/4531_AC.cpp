#include<bits/stdc++.h>
using namespace std;
int n, m;
int main(){
	scanf("%d", &n); m = (n + 1) / 2; printf("%d\n", m); printf("%d %d\n", 1, m);
	for(int i = 1; i < m; i++) printf("%d %d\n", m - i + 1, m + i);
	fflush(stdout); int p; scanf("%1d", &p);
	if(p){
		int res = 1;
		for(int i = 1; i < m; i++){
			scanf("%1d", &p);
			if(res == 1 && p) res = m - i + 1;
		}
		printf("%d\n", res);
	}else{
		int res = n;
		for(int i = 1; i < m; i++){
			scanf("%1d", &p);
			if(res == n && p) res = m + i;
		}
		printf("%d\n", res);
	}
	fflush(stdout);
	return 0;
}