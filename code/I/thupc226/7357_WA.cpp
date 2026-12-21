#include <bits/stdc++.h>
using namespace std;
long long delta_x[5][5];
long long delta_y[5][5];
long long x[5];
long long y[5];
long long u[5];
long long v[5];
pair <long long, long long> ans1, ans2, ans3;
pair <long long, long long> check[5];
bool check_avail()
{
    for (int i = 1; i <= 3; i++)
    {
        for (int j = 1; j <= 3; j++)
        {
            if (delta_x[i][j] != check[i].first - check[j].first || delta_y[i][j] != check[i].second - check[j].second)
                return false;
        }
    }
    return true;
}
void dfs(pair <long long, long long> p1, pair <long long, long long> p2, pair <long long, long long> p3, int steps)
{
    if (steps == 4)
        return;
    check[1] = p1;
    check[2] = p2;
    check[3] = p3;
    if (check_avail())
    {
        ans1 = p1;
        ans2 = p2;
        ans3 = p3;
        return;
    }
    dfs({- p1.first + p2.first + p3.first, - p1.second + p2.second + p3.second}, p2, p3, steps + 1);
    dfs(p1, {p1.first - p2.first + p3.first, p1.second - p2.second + p3.second}, p3, steps + 1);
    dfs(p1, p2, {p1.first + p2.first - p3.first, p1.second + p2.second - p3.second}, steps + 1);
    return;
}
bool check_vec(long long x_delt, long long y_delt, long long tarx, long long tary)
{
    if ((x_delt == 0 && tarx != 0) || (y_delt == 0 && tary != 0))
        return false;
    if ((x_delt == 0 && tarx == 0) && (y_delt == 0 && tary == 0))
        return true;
    if (x_delt == 0)
    {
        if (tary % y_delt == 0)
            return true;
        return false;
    }
    if (y_delt == 0)
    {
        if (tarx % x_delt == 0)
            return true;
        return false;
    }
    if (tarx % x_delt == 0 && tary % y_delt == 0 && tarx / x_delt == tary / y_delt)
        return true;
    return false;
}
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        ans1 = {-1000000001, -1000000001};
        ans2 = {-1000000001, -1000000001};
        ans3 = {-1000000001, -1000000001};
        for (int i = 1; i <= 3; i++)
            cin >> x[i] >> y[i];
        for (int i = 1; i <= 3; i++)
            cin >> u[i] >> v[i];
        for (int i = 1; i <= 3; i++)
        {
            for (int j = 1; j <= 3; j++)
            {
                delta_x[i][j] = x[i] - x[j];
                delta_y[i][j] = y[i] - y[j];
            }
        }
        dfs({u[1], v[1]}, {u[2], v[2]}, {u[3], v[3]}, 0);
        long long delta_tar_x = ans1.first - x[1];
        long long delta_tar_y = ans1.second - y[1];
        if (ans1.first == -1000000001)
            cout << "No" << endl;
        else
        {
            if (check_vec(delta_x[1][2] + delta_x[3][2], delta_y[1][2] + delta_y[3][2], delta_tar_x, delta_tar_y) || check_vec(delta_x[1][2] + delta_x[1][3], delta_y[1][2] + delta_y[1][3], delta_tar_x, delta_tar_y) || check_vec(delta_x[2][3] + delta_x[1][3], delta_y[2][3] + delta_y[1][3], delta_tar_x, delta_tar_y) || check_vec(delta_x[2][3] + delta_x[2][1], delta_y[2][3] + delta_y[2][1], delta_tar_x, delta_tar_y) || check_vec(delta_x[3][1] + delta_x[3][2], delta_y[3][1] + delta_y[3][2], delta_tar_x, delta_tar_y) || check_vec(delta_x[3][1] + delta_x[2][1], delta_y[3][1] + delta_y[2][1], delta_tar_x, delta_tar_y))
                cout << "Yes" << endl;
            else
                cout << "No" << endl;
        }
    }
    return 0;
}