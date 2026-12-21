#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	vector<int> px(4),py(4),qx(4),qy(4);
    for (int i=1;i<=3;i++)
        cin>>px[i]>>py[i];
    for (int i=1;i<=3;i++)
        cin>>qx[i]>>qy[i];

    vector<int> dx(4),dy(4);
    for (int i=1;i<=3;i++)
    {
        dx[i]=(px[i]-px[i%3+1])*(px[i]-px[i%3+1])+(py[i]-py[i%3+1])*(py[i]-py[i%3+1]);
        dy[i]=(qx[i]-qx[i%3+1])*(qx[i]-qx[i%3+1])+(qy[i]-qy[i%3+1])*(qy[i]-qy[i%3+1]);
    }

    sort(dx.begin()+1,dx.end());
    sort(dy.begin()+1,dy.end());
    
    if (dx!=dy)
    {
        cout<<"No";
        return ;
    }

    auto cross=[&](int x1,int y1,int x2,int y2)->int
    {
        return x1*y2-y1*x2;
    };

    int resp=cross(px[2]-px[1],py[2]-py[1],px[3]-px[1],py[3]-py[1]);
    int resq=cross(qx[2]-qx[1],qy[2]-qy[1],qx[3]-qx[1],qy[3]-qy[1]);

    int a=cross(qx[1]-px[1],qy[1]-py[1],px[3]-px[1],py[3]-py[1]);
    int b=cross(px[2]-px[1],py[2]-py[1],qx[1]-px[1],qy[1]-py[1]);

    if (abs(a)%abs(resp)!=0||abs(b)%abs(resp)!=0)
    {
        cout<<"No";
        return ;
    }

    if (abs(a/resp)%2!=abs(b/resp)%2)
    {
        cout<<"No";
        return ;
    }
    // cout<<"Yes";

    if ((resp>0&&resq>0)||(resp<0&&resq<0))
    {
        int spx=px[1]+px[2]+px[3],spy=py[1]+py[2]+py[3],sqx=qx[1]+qx[2]+qx[3],sqy=qy[1]+qy[2]+qy[3];
        if (abs(spx-sqx)%3==0&&abs(spy-sqy)%3==0)
            cout<<"Yes";
        else 
            cout<<"No";
    }
    else
    {
        int spx=px[1]+px[2]+px[3],spy=py[1]+py[2]+py[3],sqx=qx[1]+qx[2]+qx[3],sqy=qy[1]+qy[2]+qy[3];
        if (abs(spx+sqx)%3==0&&abs(spy+sqy)%3==0)
            cout<<"Yes";
        else 
            cout<<"No";
    }
}

signed main()
{
	cin.tie(nullptr);
	ios::sync_with_stdio(false);

	int T=1;
    cin>>T;

	while (T--)
	{
		solve();

		if (T)
			cout<<"\n";
	}

	return 0;
}
