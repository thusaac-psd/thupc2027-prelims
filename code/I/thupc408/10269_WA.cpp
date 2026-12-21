#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <cmath>

#define int long long

using namespace std;

const long double eps = 1e-10;

long double map[10][10], ans[10];

void calc()
{
	int n = 2;
    for(int i=1;i<=n;i++){
        int r=i;
        for(int j=i+1;j<=n;j++)
            if(fabs(map[r][i])<fabs(map[j][i]))
                r=j;//find_the_biggest_number_of_the_first_column（at present) 
        
        if(i!=r)swap(map[i],map[r]);//对换一行或一列,属于找最大当前系数的其中一步。（这样就可以只处理当前行的系数啦！） 
        long double div=map[i][i];
        for(int j=i;j<=n+1;j++)
            map[i][j]/=div;
        for(int j=i+1;j<=n;j++){
            div=map[j][i];
            for(int k=i;k<=n+1;k++)
                map[j][k]-=map[i][k]*div;
        }
    }
    ans[n]=map[n][n+1];
    for(int i=n-1;i>=1;i--){
        ans[i]=map[i][n+1];
        for(int j=i+1;j<=n;j++)
            ans[i]-=(map[i][j]*ans[j]);
    }//回带操作
}//https://www.luogu.com.cn/article/uys2oiuh

int check(vector<int> x, vector<int> y)
{
	for (int i = 1; i < 3; i ++ )
	{
		if (x[i + 3] - x[i] != x[i + 3 - 1] - x[i - 1]) return -1;
		if (y[i + 3] - y[i] != y[i + 3 - 1] - y[i - 1]) return -1;
	}
	long double x1 = x[0] - x[1], y1 = y[0] - y[1];
	long double x2 = x[2] - x[1], y2 = y[2] - y[1];
	long double x3 = x[0] - x[3], y3 = y[0] - y[3];
	map[1][1] = x1, map[1][2] = x2, map[1][3] = x3;
	map[2][1] = y1, map[2][2] = y2, map[2][3] = y3;
	//cout << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << ' ' << x3 << ' ' << y3 << '\n';
	calc();
	long double k1 = ans[1], k2 = ans[2];
	if (fabs(k1 - floor(k1)) > eps || fabs(k2 - floor(k2)) > eps) return -1;
	return ((((int)floor(k1 + 0.5)) * 2 + (int)floor(k2 + 0.5)) % 3 + 3) % 3;
}

bool check2(vector<int> x, vector<int> y)
{
	int p[3];
	for (int i = 0; i < 3; i ++ ) p[i] = i;
	do
	{
		vector<int> tx = x, ty = y;
		for (int i = 0; i < 3; i ++ )
			tx[i + 3] = x[p[i] + 3], ty[i + 3] = y[p[i] + 3];
		int res = check(tx, ty);
		if (res != -1)
		{
			bool success = false;
			//cout << res << '\n';
			if (res == 0)
			{
				if (x[3] - x[0] == x[4] - x[1] && x[4] - x[1] == x[5] - x[2] && 
					y[3] - y[0] == y[4] - y[1] && y[4] - y[1] == y[5] - y[2])
						success = true;
			}
			if (res == 2)
			{
				if (x[4] - x[0] == x[5] - x[1] && x[5] - x[1] == x[3] - x[2] && 
					y[4] - y[0] == y[5] - y[1] && y[5] - y[1] == y[3] - y[2])
						success = true;
			}
			if (res == 1)
			{
				if (x[5] - x[0] == x[3] - x[1] && x[3] - x[1] == x[4] - x[2] && 
					y[5] - y[0] == y[3] - y[1] && y[3] - y[1] == y[4] - y[2])
						success = true;
			}
			if (success) return true;
		}
	} while (next_permutation(p, p + 3));
	return false;
}

signed main()
{
	ios :: sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int T;
	cin >> T;
	while (T -- )
	{
		vector<int> x(6), y(6);
		for (int i = 0; i < 6; i ++ ) cin >> x[i] >> y[i];
		if (check2(x, y)) cout << "Yes" << '\n';
		else
		{
			x[0] = x[1] + x[2] - x[0];
			y[0] = y[1] + y[2] - y[0];
			if (check2(x, y)) cout << "Yes" << '\n';
			else cout << "No" << '\n';
		}
	}
	
	return 0;
}
