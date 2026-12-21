#include<bits/stdc++.h>
using namespace std;

#define MAXN 2000005

char A[MAXN],B[MAXN];
int cnt[26];

inline void solve(){
	scanf("%s%s",A + 1,B + 1);
	int len1 = strlen( A + 1 ),len2 = strlen( B + 1 );
	for( int i = 1 ; i <= len1 ; i ++ ) cnt[A[i] - 'a'] ++;
	for( int i = 1 ; i <= len2 ; i ++ ) cnt[B[i] - 'a'] ++;
	int f = 1;
	for( int i = 0 ; i < 26 ; i ++ ){
		if( cnt[i] % 2 ) f = 0;
	}
	printf("%d",f);
	for( int i = 0 ; i < 26 ; i ++ ) cnt[i] = 0;
}

signed main(){
	int t = 1; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}