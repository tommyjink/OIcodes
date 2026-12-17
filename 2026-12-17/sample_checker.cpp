#include "testlib.h"
#include <string>
#include <vector>

// The third file contains one yes/no per test. Check decisions against this
// file and reconstruct the actual matching of each submitted parentheses string.
int main(int argc, char **argv) {
    registerTestlibCmd(argc, argv);
    int t = inf.readInt();
    for (int tc = 1; tc <= t; ++tc) {
        int n = inf.readInt(), k = inf.readInt();
        std::string a = inf.readToken();
        std::string ref = ans.readToken();
        if (ref != "yes" && ref != "no") quitf(_fail, "case %d: invalid sample answer", tc);
        std::string word = ouf.readToken();
        if (!ouf.seekEoln() || (word != "yes" && word != "no"))
            quitf(_wa, "case %d: write yes or no on its own line", tc);
        if (word != ref) quitf(_wa, "case %d: wrong decision", tc);
        if (word == "no") continue;

        std::string s = ouf.readToken();
        if (int(s.size()) != 2 * n || !ouf.seekEoln())
            quitf(_wa, "case %d: expected one string of length %d", tc, 2 * n);
        std::vector<int> open;
        int pairs01 = 0;
        for (int r = 0; r < 2 * n; ++r) {
            if (s[r] == '(') {
                open.push_back(r);
                continue;
            }
            if (s[r] != ')') quitf(_wa, "case %d: invalid character at %d", tc, r + 1);
            if (open.empty()) quitf(_wa, "case %d: extra ')' at %d", tc, r + 1);
            int l = open.back();
            open.pop_back();
            if (a[l] == a[r]) quitf(_wa, "case %d: positions %d and %d have equal bits", tc, l + 1, r + 1);
            if (a[l] == '0') ++pairs01;
        }
        if (!open.empty()) quitf(_wa, "case %d: unmatched '('", tc);
        if (pairs01 != k) quitf(_wa, "case %d: found %d pairs of type 01, expected %d", tc, pairs01, k);
    }
    if (!ans.seekEof()) quitf(_fail, "extra tokens in sample answer");
    if (!ouf.seekEof()) quitf(_wa, "extra output");
    quitf(_ok, "checked decisions and constructions for %d cases", t);
}
