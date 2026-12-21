#include <iostream>
#include <numeric>
using namespace std;

bool has_solution(
    long long int p1_x, long long int p1_y,
    long long int p2_x, long long int p2_y,
    long long int p3_x, long long int p3_y,
    long long int q1_x, long long int q1_y
);

int main()
{
    unsigned int T;
    cin >> T;
    long long int ps[3][2] = {{0}}; // ps[][0] == x_i, ps[][1] == y_i
    long long int qs[3][2] = {{0}};
    // long long int x1, y1, x2, y2, x3, y3;
    bool feasible;
    for(unsigned int r = 0; r < T; r ++)
    {
        cin >> ps[0][0] >> ps[0][1] >> ps[1][0] >> ps[1][1] >> ps[2][0] >> ps[2][1];
        cin >> qs[0][0] >> qs[0][1] >> qs[1][0] >> qs[1][1] >> qs[2][0] >> qs[2][1];
        feasible = true;
        for(unsigned int i = 0; i < 3; i ++)
        {
            if(!has_solution(
                ps[i][0], ps[i][1],
                ps[(i + 1) % 3][0], ps[(i + 1) % 3][1],
                ps[(i + 2) % 3][0], ps[(i + 2) % 3][1],
                qs[i][0], qs[i][1]
            ))
            {
                feasible = false;
                break;
            }
        }
        cout << (feasible ? "Yes" : "No") << endl;
    }
    return 0;
}

bool has_solution(
    long long int p1_x, long long int p1_y,
    long long int p2_x, long long int p2_y,
    long long int p3_x, long long int p3_y,
    long long int q1_x, long long int q1_y
)
{
    long long int equation[2][3] = {
        {p2_x - p1_x, p3_x - p1_x, q1_x - p1_x},
        {p2_y - p1_y, p3_y - p1_y, q1_y - p1_y}
    };
    long long int a = 0, b = 0;
    unsigned int i1 = 0, i2 = 0;
    for(; i1 < 3; i1 ++)
    {
        if(equation[0][i1] != 0)
        {
            break;
        }
    }
    for(; i2 < 3; i2 ++)
    {
        if(equation[1][i2] != 0)
        {
            break;
        }
    }
    if(i1 == 2 || i2 == 2)
    {
        return false;
    }
    else if(i1 == 3 && i2 == 3)
    {
        return true;
    }
    if(i2 < i1) // Ensure i1 <= i2
    {
        for(unsigned int i = 0; i < 3; i ++)
        {
            swap(equation[0][i], equation[1][i]);
        }
        swap(i1, i2);
    }
    long long int m, f1, f2;
    if(i1 == i2)
    {
        m = lcm(abs(equation[0][i1]), abs(equation[1][i2]));
        f1 = m / equation[0][i1];
        f2 = m / equation[1][i2];
        for(unsigned int i = 0; i < 3; i ++)
        {
            equation[1][i] = equation[1][i] * f2 - equation[0][i] * f1;
        }
        for(i2 = i1 + 1; i2 < 3; i2 ++)
        {
            if(equation[1][i2] != 0)
            {
                break;
            }
        }
        if(i2 == 2)
        {
            return false;
        }
    }
    if(i2 == 1)
    {
        if(equation[0][1] != 0)
        {
            m = lcm(abs(equation[0][1]), abs(equation[1][1]));
            f1 = m / equation[0][1];
            f2 = m / equation[1][1];
            for(unsigned int i = 0; i < 3; i ++)
            {
                equation[0][i] = equation[0][i] * f1 - equation[1][i] * f2;
            }
        }
        a = equation[0][2] / equation[0][0];
        b = equation[1][2] / equation[1][1];
        if(equation[0][2] - a * equation[0][0] != 0)
        {
            return false;
        }
        else if(equation[1][2] - b * equation[1][1] != 0)
        {
            return false;
        }
    }
    else
    {
        if(i1 == 0)
        {
            if(equation[0][1] != 0)
            {
                long long int f = gcd(abs(equation[0][0]), abs(equation[0][1]));
                if(equation[0][2] - equation[0][2] / f * f != 0)
                {
                    return false;
                }
                long long int a1 = equation[0][0] / f;
                long long int b1 = equation[0][1] / f;
                long long int c1 = equation[0][2] / f;
                if((a1 + b1) - (a1 + b1) / 3 * 3 != 0)
                {
                    return true;
                }
                return c1 - c1 / 3 * 3 == 0;
            }
            else
            {
                a = equation[0][2] / equation[0][0];
                if(equation[0][2] - a * equation[0][0] != 0)
                {
                    return false;
                }
                return true;
            }
        }
        else
        {
            b = equation[0][2] / equation[0][1];
            if(equation[0][2] - b * equation[0][1] != 0)
            {
                return false;
            }
            return true;
        }
    }
    return (a + 2 * b) % 3 == 0;
}