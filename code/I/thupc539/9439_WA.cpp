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

bool check(vec va, vec vb, vec v)
{
    int a = va.x, c = vb.x, b = va.y, d = vb.y;
    int e = v.x, f = v.y;
    int miu = (a * f - e * b) / (d * a - c * b);
    if ((a * f - e * b) % (d * a - c * b) != 0)
    {
        return false;
    }
    if (a != 0)
    {
        if ((e - c * miu) % a != 0)
        {
            return false;
        }
    }
    else
    {
        if ((f - d * miu) % b != 0)
        {
            return false;
        }
    }
    return true;
}

int x[4], y[4];
int px[4], py[4];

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
        vec vx = {3 * (x[3] - x[1]), 3 * (y[3] - y[1])};
        vec vy = {3 * (x[2] - x[1]), 3 * (y[2] - y[1])};
        vec toroot = {x[1] - px[1], y[1] - py[1]};
        bool flag = false;
        for (int i = 0; i < 3; i++)
        {
            vec nxtt = {toroot.x + i * (x[3] + x[2] - 2 * x[1]), toroot.y + i * (y[3] + y[2] - 2 * y[1])};
            if (check(vx, vy, nxtt))
            {
                if ((equal({px[1] - px[2], py[1] - py[2]}, {x[3] - x[1], y[3] - y[1]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[2] - x[1], y[2] - y[1]})))
                {
                    cout << "Yes" << endl;
                    flag = true;
                    break;
                }
                if ((equal({px[1] - px[2], py[1] - py[2]}, {x[1] - x[2], y[1] - y[2]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[1] - x[3], y[1] - y[3]})))
                {
                    cout << "Yes" << endl;
                    flag = true;
                    break;
                }
                if ((equal({px[1] - px[2], py[1] - py[2]}, {x[1] - x[2], y[1] - y[2]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[3] - x[2], y[3] - y[2]})))
                {
                    cout << "Yes" << endl;
                    flag = true;
                    break;
                }
                if ((equal({px[1] - px[2], py[1] - py[2]}, {x[2] - x[3], y[2] - y[3]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[2] - x[1], y[2] - y[1]})))
                {
                    cout << "Yes" << endl;
                    flag = true;
                    break;
                }
                if ((equal({px[1] - px[2], py[1] - py[2]}, {x[2] - x[3], y[2] - y[3]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[1] - x[3], y[1] - y[3]})))
                {
                    cout << "Yes" << endl;
                    flag = true;
                    break;
                }
                if ((equal({px[1] - px[2], py[1] - py[2]}, {x[3] - x[1], y[3] - y[1]}) && equal({px[1] - px[3], py[1] - py[3]}, {x[3] - x[2], y[3] - y[2]})))
                {
                    cout << "Yes" << endl;
                    flag = true;
                    break;
                }
            }
        }
        if (!flag)
        {
            cout << "No" << endl;
        }
    }
    return 0;
}
