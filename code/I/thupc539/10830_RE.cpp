#include <iostream>
#define int long long
using namespace std;
struct vec
{
    int x, y;
};
bool equal(vec a, vec b)
{
    return a.x == b.x && a.y == b.y;
}
int x[4], y[4];
int px[4], py[4];
signed main()
{
    int t;
    cin >> t;
    while (t--)
    {
        for (int i = 1; i <= 3; i++)
        {
            cin >> x[i] >> y[i];
        }
        for (int i = 1; i <= 3; i++)
        {
            cin >> px[i] >> py[i];
        }
        vec vx = {(x[3] - x[1]), (y[3] - y[1])};
        vec vy = {(x[2] - x[1]), (y[2] - y[1])};
        vec toroot = {x[1] - px[1], y[1] - py[1]};
        bool flag = false;
        
        int a=px[1]-x[1],b=py[1]-y[1];
        int c=x[3]-x[1],d=y[3]-y[1];
        int e=x[2]-x[1],f=y[2]-y[1];
        int lmd=0,miu=0;
        if(c*f-d*e==0){
        	if(a*f-b*e!=0){
        		cout<<"NO\n";
        		continue;
			}
        	else lmd=0;
		}
		else{
			if((a*f-b*e)%(c*f-d*e)==0) lmd=(a*f-b*e)/(c*f-d*e);
			else{
				cout<<"NO\n";
				continue;
			}
		}
		if((a-lmd*(c+e))%(e*3)==0) miu=(a-lmd*(c+e))/(e*3);
		else{
			cout<<"NO\n";
			continue;
		}
        if ((equal({px[1] - px[2], py[1] - py[2]}, {x[3] - x[1], y[3] - y[1]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[2] - x[1], y[2] - y[1]})))
        {
            cout << "Yes" << endl;
            continue;
        }
        if ((equal({px[1] - px[2], py[1] - py[2]}, {x[1] - x[2], y[1] - y[2]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[1] - x[3], y[1] - y[3]})))
        {
            cout << "Yes" << endl;
            continue;
        }
        if ((equal({px[1] - px[2], py[1] - py[2]}, {x[1] - x[2], y[1] - y[2]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[3] - x[2], y[3] - y[2]})))
        {
            cout << "Yes" << endl;
            continue;
        }
        if ((equal({px[1] - px[2], py[1] - py[2]}, {x[2] - x[3], y[2] - y[3]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[2] - x[1], y[2] - y[1]})))
        {
            cout << "Yes" << endl;
            continue;
        }
        if ((equal({px[1] - px[2], py[1] - py[2]}, {x[2] - x[3], y[2] - y[3]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[1] - x[3], y[1] - y[3]})))
        {
            cout << "Yes" << endl;
            continue;
        }
        if ((equal({px[1] - px[2], py[1] - py[2]}, {x[3] - x[1], y[3] - y[1]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[3] - x[2], y[3] - y[2]})))
        {
            cout << "Yes" << endl;
            continue;
        }
        if (!flag)
        {
            cout << "No" << endl;
        }
    }
    return 0;
}