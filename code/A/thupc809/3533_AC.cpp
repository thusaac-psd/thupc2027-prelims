#include <bits/stdc++.h>
using namespace std;
int t, n, m, c1[27], c2[27];
string s1, s2;
int main(){
	scanf ("%d", &t);
	while (t --){
		cin >> s1 >> s2;
		n = s1.size(), m = s2.size();
		if (n%2 != m%2){
			printf ("0");
			continue;
		}
		int flag = 1;
		for (int i=0; i<26; i++) c1[i] = c2[i] = 0;
		for (int i=0; i<n; i++) c1[s1[i]-'a'] ++;
		for (int i=0; i<m; i++) c2[s2[i]-'a'] ++;
		for (int i=0; i<26; i++){
			if (c1[i]%2 != c2[i]%2) flag = 0;
		}
		printf ("%d", flag);
	}
	puts ("");
	return 0;
}
