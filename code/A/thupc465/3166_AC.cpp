# include <bits/stdc++.h>

using namespace std ;
char s1[1000005] , s2[1000005] ;
int c1[30] , c2[30] , n , m ;
void solve()
{
	memset( c1 , 0 , sizeof( c1 ) ) , memset( c2 , 0 , sizeof( c2 ) ) ;
	scanf("%s%s" , s1 + 1 , s2 + 1) ;
	n = strlen( s1 + 1 ) , m = strlen( s2 + 1)  ;
	for ( int i = 1 ; i <= n ; i++ ) c1[s1[i] - 'a'] ^= 1 ;
	for ( int i = 1 ; i <= m ; i++ ) c2[s2[i] - 'a'] ^= 1 ;
	bool ok = true ;
	for ( int i = 0 ; i < 26 ; i++ )
		if ( c1[i] != c2[i] ) ok = false ;
	if ( ok ) printf("1") ;
	else printf("0") ;
}

int main()
{
	int t ;
	scanf("%d" , &t) ;
	while ( t -- ) solve() ;
	return 0 ;
}
