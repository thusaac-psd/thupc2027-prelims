#include<bits/stdc++.h>
using namespace std;

int t,n,p[200010],rev[200010],ans,s;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> t;
	while(t--){
		cin >> n;
		s = 0;
		for(int i = 1;i <= n;i++){
			cin >> p[i];
			if(p[i] == i)s++;
		}
		ans = s;
		for(int m = 4;m <= n;m *= 2){
			rev[0] = 0;
			for(int i = 1;i < m;i++){
				rev[i] = rev[i/2]/2;
				if(i%2)rev[i] += m/2;
			}
			for(int l = 1;l+m-1 <= n;l++){
				int cur = s;
				for(int j = 0;j < m;j++){
					if(p[l+rev[j]] == l+j)cur++;
					if(p[l+j] == l+j)cur--;
				}
				ans = max(ans,cur);
			}
		}
		cout << ans <<"\n";
	}
	return 0;
}