#include <iostream>
#include <cmath>
using namespace std;

long long x[10], y[10], u[10], v[10];
long long lx[10], ly[10];

bool il(long long m, long long n, long long dv){
    long long f1, f2;
    f1 = n * lx[2] - m * ly[2];
    f2 = m * ly[1] - n * lx[1];
    // cout << f1 << ' ' << f2 << '|';
    return (f1 % dv == 0) && (f2 % dv == 0);
}

long long dis(long long a, long long b){
    return a * a + b * b;
}

int main(){
    ios :: sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while(t--){
        for(int i = 0; i < 3; ++i) cin >> x[i] >> y[i], x[i + 3] = x[i], y[i + 3] = y[i];
        for(int i = 0; i < 3; ++i) cin >> u[i] >> v[i], u[i + 3] = u[i], v[i + 3] = v[i];
        for(int i = 0; i < 3; ++i){
            lx[i] = x[i + 1] + x[i + 2] - 2 * x[i];
            ly[i] = y[i + 1] + y[i + 2] - 2 * y[i];
        }
        bool fg = true, fs = true;

        for(int i = 0; i < 3; ++i){
            fs &= x[i] == u[i];
            fs &= y[i] == v[i];
            fg &= dis(x[i] - x[i + 1], y[i] - y[i + 1]) == dis(u[i] - u[i + 1], v[i] - v[i + 1]);
        }
        if(fs)  {cout << "Yes\n"; continue;}
        if(!fg) {cout << "No\n"; continue;}

        long long dv = lx[2] * ly[1] - lx[1] * ly[2];
        if(dv) for(int i = 0; i < 3; ++i)
        fg &= il(u[i] - x[i], v[i] - y[i], dv);
        else{
            long long p = dis(u[1] - x[1], v[1] - y[1]);
            long long q = sqrt(p);
            // cout << p << ' ' << q << ' ' << lx[1] - lx[2] << '|';
            fg &= (q * q == p);
            fg &= (q % (lx[1] - lx[2]) == 0);
        }

        if(fg) cout << "Yes\n";
        else   cout << "No\n";
    }
}
/*
1
0 0 1 0 2 0
3 0 4 0 5 0
*/