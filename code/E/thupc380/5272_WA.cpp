#include<bits/stdc++.h>
using namespace std ;

typedef long long LL ;
const int N = 1e5+100 ;

int n ;
vector<pair<int,int> > ve ;
string f ;
int c[N] ;
 
int main()
{
	cin >> n ;
	int l = (n+1)/2 , len = n-l+1 ;
	for(int i = 1 ; i <= l ; i ++ ) {
		ve.push_back({i,i+len-1}) ;
	}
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
//			return 0 ;
		}
	}
	return 0 ;
}