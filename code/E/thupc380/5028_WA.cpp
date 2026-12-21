#include<bits/stdc++.h>
using namespace std ;

typedef long long LL ;
const int N = 1e5+100 ;

int n ;
vector<pair<int,int> > ve ;
void dfs( int l , int r , int mid )
{
	if( l==r ) {
		return ;
	}
	if( l+1==r ) {
		return ;
	}
	if( l+2==r ) {
		ve.push_back({l,l}) ;
		return ;
	}
	int lmid = (l+mid)/2 , rmid = (mid+1+r)/2 ;
	ve.push_back({lmid+1,rmid}) ;
	dfs(l,mid,lmid) ;
	dfs(mid+1,r,rmid) ;
}
string f ;
int c[N] ;
 
int main()
{
	cin >> n ;
	int mid = (1+n)/2 ;
	ve.push_back({1,mid}) ;
	dfs(1,n,mid) ;
	cout << ve.size() << endl ;
	for(auto R : ve ) {
		cout << R.first << ' ' << R.second << endl ;
	}
	cin >> f ;
	int num = 0 ;
	for(int i = 0 ; i < f.size() ; i ++ ) {
		if( f[i]=='0' ) {
			c[ve[i].first] -- , c[ve[i].second+1] ++ ;
		}
		else {
			num ++ ;
			c[ve[i].first] ++ ;
			c[ve[i].second+1] -- ;
		}
	}
	for(int i = 1 ; i <= n ; i ++ ) {
		c[i] += c[i-1] ;
		if( c[i]==num ) {
			printf("%d\n" , i ) ;
		}
	}
	return 0 ;
}