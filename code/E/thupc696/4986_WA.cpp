#include <bits/stdc++.h>
using namespace std;
int n, m, i, j, k, lst, nw, ans;
int main(){
	scanf("%d", &n);
	m = n+1>>1;
	cout << m << endl;
	for(i=1; i+m-1<=(n&1?n:n-1); i++) cout << i << ' ' << i+m-1 << endl;
	scanf("%1d", &lst);
	for(i=2; i<=m; i++){
		scanf("%1d", &nw);
		if(lst && !nw) ans = i-1;
		if(!lst && nw) ans = i+m-1;
		lst = nw;
	}
	if(!ans) ans = n&1?n+1>>1:n;
	printf("%d\n", ans);
	return 0;
}