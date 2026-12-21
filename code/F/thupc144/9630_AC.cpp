#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 200005

int n,a[MAXN],tmp[60];
vector<int> grid[50][60];

struct node{ int c,i,j,k; };
vector<node> Ans;

int res = 0,max2 = 0,max3 = 0;

inline void clear(){
	for( int i = 0 ; i < 50 ; i ++ )
		for( int j = 0 ; j < 60 ; j ++ ) grid[i][j].clear();
	Ans.clear();
	max3 = max2 = res = 0;
}

inline int Sett( int i , int k , int j ){
		// cerr << "任务，填满 (" << i << " " << j << ")\n";
		// for( int t = k ; t < j ; t ++ ){
			// cerr << "(" << i << "," << t << ")的任务是" << tmp[t] << "\n"; 
		// }
	for( int t = k , now = 0 ; t < j ; t ++ ){
		vector<int> &G2 = grid[i][t];
		// cerr << G2.size() << "adasad\n";
		//左边过来 now 个
		for( int jj = 1 ; jj <= ( now + tmp[t] ) / 2 ; jj ++ ){
			vector<int> X;
			if( G2.size() < 2 ) return -1;
			X.emplace_back( G2.back() ); G2.pop_back();
			X.emplace_back( G2.back() ); G2.pop_back();
			sort( X.begin() , X.end() );
			Ans.emplace_back( node{ 2 , X[0] , X[1] , 0 } );
			res ++;
			grid[i][t + 1].emplace_back( X[0] );
			// for( int i = 0 ; i <= max3 ; i ++ )
				// for( int j = 0 ; j <= max2 ; j ++ ) cerr << i << " " << j << " " << grid[i][j].size() << "\n";
			// cerr << now << " " << grid[i][t + 1].size() << "\n";
		}
		now = ( now + tmp[t] ) / 2;
	}
	return 0;
	// cerr << res << "\n";
}

inline void solve(){
	scanf("%lld",&n);
	int p = -1,S = 0,flg = 0;
	max2 = max3 = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%lld",&a[i]);
		S += a[i];
		int tmp = a[i],c2 = 0,c3 = 0;
		//除去 2 3 得相同
		while( tmp % 2 == 0 ) tmp /= 2,c2 ++;
		while( tmp % 3 == 0 ) tmp /= 3,c3 ++;
		if( p == -1 ) p = tmp;
		else{
			if( tmp != p ){
				flg = 1;
			}
		}
		grid[c3][c2].emplace_back( i );
		// cerr << c2 << "  " << c3 << "\n";
	}
	if( flg ){
		puts("No");
		clear();
		return;
	}
	for(int i=1; i<=n; i++) if(S % a[i]){ puts("No"); clear(); return; }
	while( S % 3 == 0 ) max3 ++,S /= 3;
	while( S % 2 == 0 ) max2 ++,S /= 2;
	if( S != p ){
		puts("No");
		clear();
		return;
	}
	// cerr << "??????\n";
	// cerr << "?" << max3 << " " << max2 << "\n";
	// for( int i = 0 ; i <= max3 ; i ++ )
		// for( int j = 0 ; j <= max2 ; j ++ ) cerr << i << " " << j << " " << grid[i][j].size() << "\n";
	for( int i = 0 ; i < max3 ; i ++ ){
		for( int j = max2 ; j >= 0 ; j -- ){
			vector<int> &G = grid[i][j];
			if( !G.size() ) continue;
			if( G.size() % 3 ){
				int p = 3 - G.size() % 3;
				// cerr << i << " " << j << "!\n";
				//先算出来每个位置分多少个到右边
				bool f = 0;
				for( int k = j - 1 ; k >= 0 ; k -- ){
					p *= 2;
					if( p <= grid[i][k].size() ){
						tmp[k] = p;
						f = 1;
						int r = Sett( i , k , j );
						// cerr << r << "\n";
						if( r == -1 ){
							puts("No"); clear(); return; 
						}
						break;
					}
					else{
						tmp[k] = grid[i][k].size();
						p -= tmp[k];
					}
				}
				// cerr << "???123\n";
				if( !f ){ puts("No"); clear(); return; }
			}
			// cerr << i << " " << j << " " << G.size() << "\n";
			while( G.size() >= 3 ){
				vector<int> X;
				X.emplace_back( G.back() ); G.pop_back();
				X.emplace_back( G.back() ); G.pop_back();
				X.emplace_back( G.back() ); G.pop_back();
				sort( X.begin() , X.end() );
				Ans.emplace_back( node{ 3 , X[0] , X[1] , X[2] } );
				grid[i + 1][j].emplace_back( X[0] );
				res += 2;
			}
		}
	}
	// cerr << max2 << " " << max3 << "\n";
	for( int j = max2 ; j >= 0 ; j -- ){
		if( !grid[max3][j].size() ) continue;
		//从左往右合	
		for( int k = 0 ; k < j ; k ++ ) tmp[k] = grid[max3][k].size();
		// cerr << "asd\n";
		int r = Sett( max3 , 0 , j );
		// cerr << r << "\n";
		if( r == -1 ){
			puts("No"); clear(); return;
		}
		// cerr << "asdf" << res << " " << grid[max3][j].size() << "\n";
		int cnt = grid[max3][j].size();
		if( !( cnt & ( cnt - 1 ) ) && res == n - cnt ){
			for( int jj = 1 ; jj < cnt ; jj *= 2 ){
				while( grid[max3][j].size() >= 2 ){
					vector<int> &G2 = grid[max3][j];
					vector<int> X;
					X.emplace_back( G2.back() ); G2.pop_back();
					X.emplace_back( G2.back() ); G2.pop_back();
					sort( X.begin() , X.end() );
					Ans.emplace_back( node{ 2 , X[0] , X[1] , 0 } );
					res ++;
					grid[max3][j + 1].emplace_back( X[0] );
				}
				j ++;
			}
		}
		break;
	}
	if( res != n - 1 ){ puts("No"); clear(); return; }
	puts("Yes");
	printf("%lld\n",Ans.size());
	for( node N : Ans ){
		if( N.c == 2 ) printf("%lld %lld %lld\n",N.c,N.i,N.j);
		else printf("%lld %lld %lld %lld\n",N.c,N.i,N.j,N.k);
	}
	clear();
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}