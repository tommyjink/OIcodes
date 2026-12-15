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
    if(S.size()==2)
        ans.push_back({S[0],S[1]});
    if(S.size()<=2)return;
    int x=rd(0,S.size()-1)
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

}