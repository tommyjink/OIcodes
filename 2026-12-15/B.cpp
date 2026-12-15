#include<bits/stdc++.h>
#include "cactus.h"
#define pii pair<int,int>
using namespace std;
const int N=2005;
int tot,rt[N];
vector<pii> ans;
int ask(int p,const vector<pii> &e)
{
    tot++;
    return query(p,e);
}
int check(int r,int x,int y)
{
    return ask(0,{{x,r},{y,r}});
}
int rd(int x,int y)
{
    return x+rand()%(y-x+1);
}
void cal(const vector<int> &S)
{
    int n=S.size();
    if(n==2)
        ans.push_back({S[0],S[1]});
    if(n<=2)return;
    int x=S[rd(0,n-1)],y=x,z=x;
    while(y==x)y=S[rd(0,n-1)];
    while(z==x||z==y)z=S[rd(0,n-1)];
    int r=x;
    if(check(x,y,z))r=x;
    else if(check(y,x,z))r=y;
    else if(check(z,x,y))r=z;
    else for(int v:S)
        if(v!=x&&v!=y&&v!=z&&ask(0,{{v,x},{v,y},{v,z}}))
            r=v;
    vector<int> pre;
    vector<vector<int>> b;
    for(int x:S)
    {
        if(x==r)continue;
        int L=0,R=b.size()-1;
        int p=pre.empty()?0:pre.back();
        if(ask(p,{{r,x}}))
        {
            b.push_back({x});
            pre.push_back(tot);
            continue;
        }
        while(L<R)
        {
            int mid=L,t=0;
            for(int i=L;i<=R;i++)t+=b[i].size();
            t/=2;
            while(mid<=R&&t>=(int)b[mid].size())
            {
                t-=b[mid].size();
                mid++;
            }
            if(mid<R&&ask(pre[mid],{{r,x}}))L=mid+1;
            else if(mid>L&&!ask(pre[mid-1],{{r,x}}))R=mid-1;
            else
            {
                L=mid;
                break;
            }
        }
        b[L].push_back(x);
    }
    for(vector<int> &c:b)
    {
        int v=c[0];
        for(int x:c)
            if(x!=v&&check(x,v,r))v=x;
        ans.push_back({r,v});
        cal(c);
    }
}
void solve(int n, int id)
{
    srand(time(0));
    vector<int> l;
    ans.clear();
    tot=0;
    for(int i=1;i<=n;i++)
        l.push_back(i);
    cal(l);
    answer(ans);
}