#include<iostream>
#define int long long 
using namespace std;
int T, x1, x2, x3, y1, y2, y3, u1, u2, u3, v1, v2, v3;
int det(int a, int b, int c, int d)
{
	return a*d-b*c;
}
signed main()
{
	cin >> T;
	for(int t = 0; t < T; t++)
	{
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
		cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
		//u1 = x1 + x(x2-x1) + y(x3-x1)
		//v1 = y1 + x(y2-y1) + y(y3-y1)
		if(det(u1-x1,x3-x1,v1-y1,y3-y1) % det(x2-x1,x3-x1,y2-y1,y3-y1) ||
		det(x2-x1,u1-x1,y2-y1,v1-y1) % det(x2-x1,x3-x1,y2-y1,y3-y1) ||
		det(u2-x1,x3-x1,v2-y1,y3-y1) % det(x2-x1,x3-x1,y2-y1,y3-y1) ||
		det(x2-x1,u2-x1,y2-y1,v2-y1) % det(x2-x1,x3-x1,y2-y1,y3-y1) ||
		det(u3-x1,x3-x1,v3-y1,y3-y1) % det(x2-x1,x3-x1,y2-y1,y3-y1) ||
		det(x2-x1,u3-x1,y2-y1,v3-y1) % det(x2-x1,x3-x1,y2-y1,y3-y1))
		{
			cout << "No" << endl;
			continue;
		}
		int p1 = det(u1-x1,x3-x1,v1-y1,y3-y1) / det(x2-x1,x3-x1,y2-y1,y3-y1);
		int q1 = det(x2-x1,u1-x1,y2-y1,v1-y1) / det(x2-x1,x3-x1,y2-y1,y3-y1);
		int p2 = det(u2-x1,x3-x1,v2-y1,y3-y1) / det(x2-x1,x3-x1,y2-y1,y3-y1);
		int q2 = det(x2-x1,u2-x1,y2-y1,v2-y1) / det(x2-x1,x3-x1,y2-y1,y3-y1);
		int p3 = det(u3-x1,x3-x1,v3-y1,y3-y1) / det(x2-x1,x3-x1,y2-y1,y3-y1);
		int q3 = det(x2-x1,u3-x1,y2-y1,v3-y1) / det(x2-x1,x3-x1,y2-y1,y3-y1);
		//cout << p1 << q1 << p2 << q2 << p3 << q3;
		if(((q1 - p1) % 3 + 3) % 3 != 0 || ((q2 - p2) % 3 + 3) % 3 != 2 || ((q3 - p3) % 3 + 3) % 3 != 1)
		{
			cout << "No" << endl;
			continue;
		}
		if((p2 - p1)*(p2 - p1)+(q2 - q1)*(q2 - q1)+(p3 - p1)*(p3 - p1)+(q3 - q1)*(q3 - q1)+(p3 - p2)*(p3 - p2)+(q3 - q2)*(q3 - q2)>4)
		{
			cout << "No" << endl;
			continue;
		}
		cout << "Yes" << endl;
	}
}