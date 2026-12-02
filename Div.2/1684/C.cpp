#include <iostream>
#include <vector>
#include <deque>

using namespace std;

typedef long long ll;

int main()
{
    ll t; cin >> t;
    while (t--)
    {
        ll n, m; cin >> n >> m;
        vector<vector<ll>> v(n, vector<ll>(m));
        vector<ll> lookup(m);
        for (int i=0; i < m; i++) lookup[i] = i;
        pair<ll, ll> range = {-1,-1};
        deque<int> mStack;
        bool f = 0;
        for (int i = 0; i < n; i++)
        {
            if (!mStack.empty() && !f) mStack.clear();
            for (int j = 0; j < m; j++)
            {
                cin >> v[i][j];

                if (f) continue;

                bool did = 0;
                while (!mStack.empty() && v[i][mStack.back()] > v[i][j])
                {
                    if (v[i][mStack.front()] > v[i][j])
                    {
                        range = {mStack.front(), j};
                        did = 1;
                        break;
                    }

                    mStack.pop_front();
                }
                if (!did)
                    mStack.push_back(j);
            }
            if (f) continue;
            if (range.first == -1) continue;
            lookup[range.first] = range.second;
            lookup[range.second] = range.first;
            f = 1;
        }

        if (range.first == -1 && range.second == -1)
        {
            cout << "1 1\n";
            continue;
        }

        f = true;
        for (int i = 0; i < n; i++)
        {
            for (int j = 1; j < m; j++)
            {
                if (v[i][lookup[j-1]] > v[i][lookup[j]])
                {
                    cout << "-1\n";
                    f = false;
                    break;
                }

            }
            if (!f)
                break;

        }
        if (f)
            cout << range.first + 1 << " " << range.second + 1 << endl;

    }
    return 0;
}
