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
	int l = (n+1)/2 , len = n-l ;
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
		if( f[0]=='0' && f[i]=='1' ) {//首次出现 
			printf("%d\n" , i+len ) ;
			return 0 ;
		}
		if( f[0]=='1' && f[i]=='0' ) {
			printf("%d\n" , i ) ;
			return 0 ;
		}
	}
	if( f[0]=='0' ) {
		printf("%d\n" , n ) ;
	}
	else {
		printf("%d\n" , l ) ;
	}
	return 0 ;
}