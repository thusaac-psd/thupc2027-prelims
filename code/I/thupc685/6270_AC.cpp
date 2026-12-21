#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
const int N = 2e5+10, MOD = 998244535;
void calc()
{
	int x1, y1, x2, y2, x3, y3;
	cin >>x1>>y1>>x2>>y2>>x3>>y3;
	int u1, v1, u2, v2, u3, v3;
	cin >>u1>>v1>>u2>>v2>>u3>>v3;
	if(x1==u1&&x2==u2&&x3==u3&&y1==v1&&y2==v2&&y3==v3) return cout<<"yes\n",void();
	if(x1-x2==u1-u2&&y1-y2==v1-v2&&x1-x3==u1-u3&&y1-y3==v1-v3 ||
//	   x1-x2==u1-u3&&y1-y2==v1-v3&&x1-x3==u1-u2&&y1-y3==v1-v2 ||
//	   x1-x2==u2-u1&&y1-y2==v2-v1&&x1-x3==u2-u3&&y1-y3==v2-v3 ||
	   x1-x2==u2-u3&&y1-y2==v2-v3&&x1-x3==u2-u1&&y1-y3==v2-v1 ||
//	   x1-x2==u3-u1&&y1-y2==v3-v1&&x1-x3==u3-u2&&y1-y3==v3-v2 ||
	   x1-x2==u3-u1&&y1-y2==v3-v1&&x1-x3==u3-u2&&y1-y3==v3-v2)
	{
		ck:
		int a1, b1, a2, b2, a3, b3, t;
		if(x1-x2==u1-u2&&y1-y2==v1-v2&&x1-x3==u1-u3&&y1-y3==v1-v3)
			a1=u1, b1=v1, a2=u2, b2=v2, a3=u3, b3=v3, t=1;
//		if(x1-x2==u1-u3&&y1-y2==v1-v3&&x1-x3==u1-u2&&y1-y3==v1-v2)
//			a1=u1, b1=v1, a2=u3, b2=v3, a3=u2, b3=v2, t=2;
//		if(x1-x2==u2-u1&&y1-y2==v2-v1&&x1-x3==u2-u3&&y1-y3==v2-v3)
//			a1=u2, b1=v2, a2=u1, b2=v1, a3=u3, b3=v3, t=3;
		else if(x1-x2==u2-u3&&y1-y2==v2-v3&&x1-x3==u2-u1&&y1-y3==v2-v1)
			a1=u2, b1=v2, a2=u3, b2=v3, a3=u1, b3=v1, t=4;
//		if(x1-x2==u3-u1&&y1-y2==v3-v1&&x1-x3==u3-u2&&y1-y3==v3-v2)
//			a1=u3, b1=v3, a2=u1, b2=v1, a3=u2, b3=v2, t=5;
		else if(x1-x2==u3-u1&&y1-y2==v3-v1&&x1-x3==u3-u2&&y1-y3==v3-v2)
			a1=u3, b1=v3, a2=u2, b2=v2, a3=u1, b3=v1, t=6;
		else  return cout<<"no\n",void();
		// (x3-x1)k+(x2-x1)l=a1-x1
		// (y3-y1)k+(y2-y1)l=b1-y1
		// l = ((a1-x1)*(y3-y1)-(x3-x1)*(b1-y1))/((x2-x1)*(y3-y1)-(y2-y1)*(x3-x1))
//		cout << t; 
		int lp = (a1-x1)*(y3-y1)-(x3-x1)*(b1-y1),
			lq = (x2-x1)*(y3-y1)-(y2-y1)*(x3-x1);
		if(lp % lq) return cout<<"no\n",void();
		int kp = (a1-x1)*(y2-y1)-(x2-x1)*(b1-y1),
			kq = (x3-x1)*(y2-y1)-(y3-y1)*(x2-x1);
		if(kp % kq) return cout<<"no\n",void();
		int l = lp/lq, k=kp/kq;
		l = (l%3+3)%3, k = (k%3+3)%3; 
		if(t==1)
		{
			if(l == k) return cout<<"yes\n", void();
			return cout<<"no\n",void();
		}
		if(t==4)
		{
			if(l==(k+1)%3) return cout<<"yes\n", void();
			return cout<<"no\n",void();
		}
		if(t==6)
		{
			if(k==(l+1)%3) return cout<<"yes\n", void();
			return cout<<"no\n",void();
		}
		return cout<<"no\n",void();
	}
	x1 = x2+x3-x1;
	y1 = y2+y3-y1;
	goto ck; 
}
signed main()
{
	ios::sync_with_stdio(0); cin.tie(0);
	int T;
	cin >> T;
	while(T--) calc(); 
	return 0;
}
