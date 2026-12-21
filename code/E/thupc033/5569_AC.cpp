#include <bits/stdc++.h>
using namespace std;
#define fir first
#define sec second
template <class TT>
using vc=vector<TT>;

int main(){
    // ios::sync_with_stdio(0);
    // cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    if(n == 2){
        cout << "1\n1 1" << endl;
        string s;
        cin >> s;
        if(s[0] == '0') cout << 2 << endl;
        else cout << 1 << endl;
    }
    else{
        int m=(n+1)/2;
        cout << m << "\n";
        vc<int> l(m+1), r(m+1);
        l[1]=1; r[1]=2;
        cout << "1 2\n";
        for(int i=2;i <= m-1;i++){
            l[i]=i*2-2; r[i]=i*2;
            cout << i*2-2 << " " << i*2 << "\n";
        }
        if(n % 2 == 0){
            l[m]=n-2; r[m]=n-1;
            cout << n-2 << " " << n-1 << "\n";
        }
        else{
            l[m]=n-1; r[m]=n;
            cout << n-1 << " " << n << "\n";
        }
        string s;
        cin >> s;
        if(n % 2 == 0){
            int cnt=0;
            for(int i=0;i < m;i++){
                if(s[i] == '1') cnt++;
            }
            for(int i=0;i < m;i++){
                if(s[i] == '1'){
                    if(i == m-1){
                        cout << n-1 << endl;
                        exit(0);
                    }
                    else{
                        if(cnt == 1) cout << r[i+1]-1 << endl;
                        else cout << r[i+1] << endl;
                        exit(0);
                    }
                }
            }
            cout << n << endl;
            exit(0);
        }
        else if(n % 2 == 1){
            int cnt=0;
            for(int i=0;i < m;i++){
                if(s[i] == '1') cnt++;
            }
            for(int i=0;i < m;i++){
                if(s[i] == '1'){
                    if(i == m-1){
                        cout << n << endl;
                        exit(0);
                    }
                    else{
                        if(cnt == 1) cout << r[i+1]-1 << endl;
                        else cout << r[i+1] << endl;
                        exit(0);
                    }
                }
            }
        }
    }
}