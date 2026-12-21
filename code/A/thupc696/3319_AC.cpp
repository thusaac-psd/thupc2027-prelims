#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int T, n, m, i, j, k, c[30];
char a[N], b[N];
int main() {
	scanf("%d", &T);
	while (T--) {
		memset(c, 0, sizeof(c));
		scanf("%s%s", a+1, b+1); 
		n = strlen(a+1);
		for (i=1; i<=n; i++) c[a[i]-'a']++;
		n = strlen(b+1); 
		for (i=1; i<=n; i++) c[b[i]-'a']--;
		for (i=0; i<26; i++)  {
			if (abs(c[i])&1) break;
		}
		if (i < 26) printf("0");
		else printf("1");
	}
	return 0;
}
