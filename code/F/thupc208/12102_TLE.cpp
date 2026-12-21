#include<bits/stdc++.h>
using namespace std ;
const int N = 1e6 + 10 ;
int n , a[N] , b[64][64] ;
vector<int> ID[64][64] ;
int down[N] ;
int GG(int x) {
    if(x < 3) return 0 ;
 if(x % 3 == 1) return (x - 4) / 3 ;
 return x / 3 ;
}
void solve() {
    vector<array<int , 4>> ans ;
    cin >> n ; int sum = 0 ;
    for(int i = 0 ;i < 64 ; i ++ ) for(int j = 0; j < 64 ; j++ ) ID[i][j].clear() , b[i][j] = 0 ;
    for(int i= 1 ; i <= n ;i ++ ) {
        cin >> a[i] ; 
        sum += a[i] ;int x , y ; x = y = 0;
        while(a[i] % 2== 0 ) x ++ , a[i] /= 2 ;
        while(a[i] % 3 == 0) y ++ , a[i] /= 3 ;
        b[x][y] ++ ;
        // cout << x<< ' ' << y << '\n' ;
        ID[x][y].push_back(i) ;
    }
    int w , h ; w = 0 , h = 0;
    // cout 、
    while(sum % 2== 0) w ++ , sum /= 2 ;
    while(sum % 3 == 0) h ++ , sum /= 3 ;
    // cout << w << ' ' << h << '\n' ;
    for(int i = w + 1 ; i < 64; i++ ) {
        for(int j = 0 ;j < 64; j ++ ) if(b[i][j]) {cout << "No\n" ; return ; }
    }
    for(int i = h + 1 ; i < 64; i++ ) {
        for(int j = 0 ;j < 64; j ++ ) if(b[j][i]) {cout << "No\n" ; return ; }
    }
    for(int i = 1 ; i <= n; i ++ ) {
        if(a[i] != sum) {cout << "No\n" ; return ; }
    } // cout << "!\n" ;
    // for(int i = 1 ; i <= 
   // cout << w << ' ' << h << '\n' ;
    for(int j = 0 ; j < h ; j ++ ) {
        int nw = 0 ;
        for(int i = w ; ~i ; i -- ) {
            nw *= 2; int nd = nw ;
            if(b[i][j] < nw) {
               int k = (nw - b[i][j]) / 2 ;
               if(nw % 2 != b[i][j] % 2 ) k += 2; 
               nw = k ;
            }else {
                nw = (b[i][j] - nw == 1) ;
            } 
            if(i == w) {
                if(b[i][j] == 1) nw = 2 ;
                else if(b[i][j] == 2)nw = 1 ;
            }
            down[i] = nd ;
        // cout << nw << '\n' ;
        } 
        if(nw) {cout << "No\n" ; return ;}
        // for(int i = 0 ; i <= w ; i ++ ) {
        //     cout << b[i][j] << ' ' << down[i] << '\n' ;}
        for(int i = 0 ; i <= w ; i ++ ) {
            // cout << b[i][j] << ' ' << down[i] << '\n' ;
            for(int t = 1 ; t <= down[i] / 2 ; t ++ ) {
                 b[i][j] -= 2 ;
                 int z = ID[i][j].back() ; ID[i][j].pop_back() ;
                 ans.push_back({2 , ID[i][j].back() , z , -1}) ;
                 ID[i + 1][j].push_back(ID[i][j].back()) ; ID[i][j].pop_back() ;
                 b[i + 1][j] ++ ;
            }
            while(b[i][j] >= 3 && b[i][j] != 4) {
                 b[i][j] -= 3 ;
                 int z = ID[i][j].back() ; ID[i][j].pop_back() ;
                 int z2 = ID[i][j].back() ; ID[i][j].pop_back() ;
                 ans.push_back({3 , ID[i][j].back() , z , z2}) ;
                 ID[i][j + 1].push_back(ID[i][j].back()) ; ID[i][j].pop_back() ;
                 b[i][j + 1] ++ ;
            }
            while(b[i][j] ) {
                 b[i][j] -= 2 ;
                 int z = ID[i][j].back() ; ID[i][j].pop_back() ;
                 ans.push_back({2 , ID[i][j].back() , z , -1}) ;
                 ID[i + 1][j].push_back(ID[i][j].back()) ; ID[i][j].pop_back() ;
                 b[i + 1][j] ++ ;
            }
        }
    }
    for(int i = 0 ; i < w ; i ++ ) {
        if(b[i][h] % 2 == 1) {
cout << "No\n" ; return ; 
        }
        
            while(b[i][h] ) {
                 b[i][h] -= 2 ;
                 int z = ID[i][h].back() ; ID[i][h].pop_back() ;
                 ans.push_back({2 , ID[i][h].back() , z , -1}) ;
                 ID[i + 1][h].push_back(ID[i][h].back()) ; ID[i][h].pop_back() ;
                 b[i + 1][h] ++ ;
            }
    }
    cout << "Yes\n" ;
    for(auto [op , x , y, z] : ans) {
        cout << op << ' ' << x << ' ' << y << ' ' ;
        if(op == 3) cout << z << ' ' ;
        cout << '\n' ;
    }
}
int main() {
    int T ; cin >> T ;
    while(T -- ) solve() ;
    return 0 ;
}