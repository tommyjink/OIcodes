#include <bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int, int>
using namespace std;
const int N = 5e5 + 10, INF = 1e18;
int n, q, a[N], x[N], nxt[N];
int lst[N], sum[N];
void solve()
{
	cin >> n >> q;
	for (int i = 1; i <= n; i++)
		cin >> a[i], sum[i] = sum[i - 1] + a[i];
	sum[n + 1] = 0;
	x[0] = -INF;
	for (int i = 1; i <= n; i++)
		cin >> x[i];
	x[n + 1] = INF;
	priority_queue<pii, vector<pii>, greater<pii>> pq;
	for (int i = 1; i <= n; i++)
		nxt[i] = n + 1, lst[i] = 0;
	for (int i = 1; i <= n; i++)
	{
		while (!pq.empty() && a[i] > 2 * pq.top().first)
		{
			pii t = pq.top();
			pq.pop();
			nxt[t.second] = i;
		}
		pq.push({a[i], i});
	}
	while (!pq.empty())
		pq.pop();
	for (int i = n; i >= 1; i--)
	{
		while (!pq.empty() && a[i] > pq.top().first * 2)
		{
			pii t = pq.top();
			pq.pop();
			lst[t.second] = i;
		}
		pq.push({a[i], i});
	}

	while (q--)
	{
		int b, y, h;
		cin >> b >> y >> h;
		int r = lower_bound(x + 1, x + 1 + n, y) - x;
		int l = r - 1;

		int dir = 0;
		while (h >= 0 && ((l > 0 && b >= a[l]) || (r <= n && b >= a[r])))
		{
			if (dir == 0)
			{
				if (h < x[r] - y)
					break;

				h -= x[r] - y;
				y = x[r];

				while (r <= n && b >= a[r])
				{

					if (h < (x[nxt[r]] - x[r]))
					{
						int rr = upper_bound(x + 1, x + 1 + n, x[r] + h) - x - 1;

						h = -1;
						b += sum[rr] - sum[r - 1];
						break;
					}
					h -= x[nxt[r]] - x[r];
					b += sum[nxt[r] - 1] - sum[r - 1];
					r = nxt[r];
					y = x[r];
				}
				dir ^= 1;
			}
			else
			{
				if (h < y - x[l])
					break;
				h -= y - x[l];
				y = x[l];

				while (l > 0 && b >= a[l])
				{

					if (h < (x[l] - x[lst[l]]))
					{

						int ll = lower_bound(x + 1, x + 1 + n, x[l] - h) - x;

						h = -1;
						b += sum[l] - sum[ll - 1];
						break;
					}
					h -= x[l] - x[lst[l]];
					b += sum[l] - sum[lst[l]];
					l = lst[l];
					y = x[l];
				}
				dir ^= 1;
			}
		}
		cout << b << " ";
	}
	cout << endl;
}
signed main()
{
	freopen("brave.in", "r", stdin);
	freopen("brave.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c, t;
	cin >> c >> t;

	while (t--)
		solve();
	return 0;
}
