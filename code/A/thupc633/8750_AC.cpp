#include <bits/stdc++.h>
using namespace std;
int cnt[26],cnt2[26];
int main(){
	int T;
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	string ans;
    while (T--){
		string A,B;
		cin >> A >> B;
		memset(cnt,0,sizeof cnt);
		memset(cnt2,0,sizeof cnt2);
		int n=A.size(),m=B.size();
		if ((n+m)%2){
			ans+='0';
			continue;
		}
		if (A==B){
			ans+='1';
			continue;
		}
		for (int i=0;i<n;i++)
			cnt[A[i]-'a']++;
		for (int i=0;i<m;i++)
			cnt2[B[i]-'a']++;
		bool ok=0;
		for (int i=0;i<26;i++)
			if ((cnt[i]+cnt2[i])%2){
				ok=1;
				break;
			}
		if (ok) {
			ans+='0';
			continue;
		}
		ok=0;
		for (int i=0;i<26;i++)
			if (cnt[i]>1){
				ok=1;
			}
		if (ok){
			ans+='1';
		}
		else{
			ok=0;
			for (int i=0;i<26;i++){
				if (cnt[i])
					if (!cnt2[i])
						ok=1;
			}
			if (!ok)
				ans+='1';
			else
				ans+='0';
		}
	}	
	cout << ans;
}
