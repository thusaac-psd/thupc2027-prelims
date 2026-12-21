#include<bits/stdc++.h>
using namespace std;

#define MAXN 2000005

int n,m,cnt[26];
char s[MAXN];

//不难发现原题 CF2261D

inline void solve(){
	scanf("%d",&n);
	m = ( n + 1 ) / 2;
	printf("%d\n",m);
	for( int i = 1 , l = 1 ; i <= m ; i ++ , l ++ )
		printf("%d %d\n",l,l + n / 2 - 1);
	fflush( stdout );
	scanf("%s",s + 1);
	int l = n,r = 0;
	for( int i = 1 ; i <= m ; i ++ ) if( s[i] == '1' ) r = i;
	for( int i = m ; i >= 1 ; i -- ) if( s[i] == '1' ) l = i;
	int ans = 0;
	if( !r ) ans = n;
	else{
		if( l == 1 && r == n ) ans = l + n / 2 - 1;
		else if( l == 1 ) ans = r;
		else
			ans = l + n / 2 - 1;
	}
	printf("%d\n",ans);
	fflush( stdout );
}

signed main(){
	int t = 1;
	while( t -- ) solve();
	return 0;
}