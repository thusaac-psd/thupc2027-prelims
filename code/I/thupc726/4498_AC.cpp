#include <iostream>
using namespace std;
int T;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> T;
    while(T--){
        long long X1,Y1,X2,Y2,X3,Y3,U1,V1,U2,V2,U3,V3;
        cin >> X1 >> Y1 >> X2 >> Y2 >> X3 >> Y3 >> U1 >> V1 >> U2 >> V2 >> U3 >> V3;
        bool flag = 0;
        for(int o1 = 0;o1 < 2;o1++){
            for(int o2 = 0;o2 < 3;o2++){
                long long a = X1 - X2,b = Y1 - Y2,c = X3 - X2,d = Y3 - Y2,e = U1 - X1,f = V1 - Y1;
                if(a == U1 - U2 && b == V1 - V2 && c == U3 - U2 && d == V3 - V2){
                    long long tmp = a * d - b * c,tmpx = d * e - c * f,tmpy = a * f - b * e;
                    if(!(tmpx % tmp) && !(tmpy % tmp)){
                        tmpx /= tmp;
                        tmpy /= tmp;
                        if(((tmpx - tmpy) % 3 + 3) % 3 == o2){
                            flag = 1;
                        }
                    }
                }
                long long tmpu = U3,tmpv = V3;
                U3 = U2;
                V3 = V2;
                U2 = U1;
                V2 = V1;
                U1 = tmpu;
                V1 = tmpv;
            }
            X2 = X1 + X3 - X2;
            Y2 = Y1 + Y3 - Y2;
        }
        if(flag){
            cout << "Yes\n";
        }
        else{
            cout << "No\n";
        }
    }
    return 0;
}