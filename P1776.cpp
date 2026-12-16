#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;
const int N=1e5+10;
int n,m,f[N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        int v,w,s;
        cin>>v>>w>>s;
        for(int r=0;r<w&&r<=m;r++)
        {
            deque<pii> q;
            for(int j=r,t=0;j<=m;j+=w,t++)
            {
                int x=f[j]-t*v;
                while(!q.empty()&&q.front().first<t-s)q.pop_front();
                while(!q.empty()&&q.back().second<x)q.pop_back();
                q.push_back({t,x});
                f[j]=q.front().second+t*v;
            }
        }
    }
    cout<<f[m]<<endl;
    return 0;
}