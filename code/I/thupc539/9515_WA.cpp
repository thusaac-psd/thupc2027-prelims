#include <iostream>
#define int long long
#define endl "\n"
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

bool check()
{
    int a = x[2] - x[1], c = x[3] - x[1], b = y[2] - y[1], d = y[3] - y[1];
    int e = px[1] - x[1], f = py[1] - y[1];
    int miu = (a * f - e * b) / (d * a - c * b);
    if (miu * (d * a - c * b) != (a * f - e * b))
    {
        return false;
    }
    int lambda = 0;
    if (a != 0)
    {
        lambda = (e - c * miu) / a;
        if ((e - c * miu) % a != 0)
        {
            return false;
        }
    }
    else
    {
        lambda = (f - d * miu) / b;
        if ((f - d * miu) % b != 0)
        {
            return false;
        }
    }
    if ((lambda - miu) % 3 == 0)
    {
        return true;
    }
    return false;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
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
        if (check())
        {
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
        }
        if (!flag)
        {
            cout << "No" << endl;
        }
    }
    return 0;
}
