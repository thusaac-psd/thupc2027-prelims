#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 10

struct vec2{
	int x,y;
	inline vec2 operator +( vec2 B ){
		return vec2{ x + B.x , y + B.y };
	}
	inline vec2 operator -( vec2 B ){
		return vec2{ x - B.x , y - B.y };
	}
}A[3],d1,d2,B[3],id[3];

inline int Solve( int X , int Y , int &x , int &y ){
	int yy = ( X * d1.y - Y * d1.x );
	int xx = ( d2.x * d1.y - d2.y * d1.x );
	if( yy % xx ) return -1;
	y = yy / xx;
	yy = ( X * d2.y - Y * d2.x );
	xx = ( d1.x * d2.y - d2.x * d1.y );
	if( yy % xx ) return -1;
	x = yy / xx;
	return 1;
}

inline void solve(){
	scanf("%lld%lld%lld%lld%lld%lld",&A[0].x,&A[0].y,&A[1].x,&A[1].y,&A[2].x,&A[2].y);
	d1 = A[1] - A[0],d2 = A[2] - A[0];
	scanf("%lld%lld%lld%lld%lld%lld",&B[0].x,&B[0].y,&B[1].x,&B[1].y,&B[2].x,&B[2].y);
	//(0,0) (1,0) (1,1)
	for( int i = 0 ; i < 3 ; i ++ ){
		int p = Solve( B[i].x , B[i].y , id[i].x , id[i].y );
		// cerr << id[i].x << " " << id[i].y << "\n";
		if( p == -1 ){
			puts("No");
			// cerr << "?1\n";
			return;
		}
	}
	for( int i = 0 ; i < 3 ; i ++ ){
		if( ( id[i].x - id[i].y + 3 ) % 3 != i ){
			puts("No");
			// cerr << "?2\n";
			return;
		}
	}
	vector<int> S,T;
	for( int i = 0 ; i < 3 ; i ++ ){
		for( int j = i + 1 ; j < 3 ; j ++ ){
			int D1 = ( A[i].x - A[j].x ) * ( A[i].x - A[j].x ) + ( A[i].y - A[j].y ) * ( A[i].y - A[j].y );
			S.emplace_back( D1 );
			int D2 = ( B[i].x - B[j].x ) * ( B[i].x - B[j].x ) + ( B[i].y - B[j].y ) * ( B[i].y - B[j].y );
			T.emplace_back( D2 );
			// if( D1 != D2 ){
				// puts("No");
			// cerr << "?3\n";
				// return;
			// }
		}
	}
	sort( S.begin() , S.end() );
	sort( T.begin() , T.end() );
	if( S == T ) puts("Yes");
	else puts("No");
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}