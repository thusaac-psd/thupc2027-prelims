#include<bits/stdc++.h>
using namespace std;
long long t, cnt1[26], cnt2[26]; char s1[1000006], s2[1000006];
int main(){
	scanf("%lld", &t);
	while(t--){
		scanf("%s%s", s1 + 1, s2 + 1); memset(cnt1, 0, sizeof(cnt1)), memset(cnt2, 0, sizeof(cnt2));
		long long n = strlen(s1 + 1), m = strlen(s2 + 1), ans = 1;
		for(int i = 1; i <= n; i++) cnt1[s1[i] - 'a']++;
		for(int i = 1; i <= m; i++) cnt2[s2[i] - 'a']++;
		for(int i = 0; i < 26; i++) ans &= (cnt1[i] % 2 == cnt2[i] % 2);
		printf("%lld", ans);
	} return 0;
} 