#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

const vector<string> valid_titles = {
    "qingdianmenpiao", "zhanlanquxunbao", "manghechoujiang", "huanguangliuying",
    "jimuxiaochu", "jimuxiaochuyouxi", "qipanduiyi", "qipanduiyiyouxi",
    "lunwenshengao", "shejiaowangluo", "nianjianzhengli", "gongdianwangluo",
    "liuguangjiemi", "xingtuchonghui", "qingdianliunian",
    "ticket", "hunt", "unboxing", "photo", "cubes",
    "tactics", "essay", "network",
    "yearbook", "electricity", "aura", "redrawing", "souvenir",
    "thupc", "thupctenyears"
};

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    string ans = ouf.readWord();
    string lower_ans = ans;
    for (char &c : lower_ans) {
        c = tolower(c);
    }

    bool ok = false;
    for (const string& title : valid_titles) {
        if (lower_ans == title) {
            ok = true;
            break;
        }
    }

    if (ok) {
        quitf(_ok, "Valid activity name: %s", ans.c_str());
    } else {
        quitf(_wa, "Invalid activity name: %s", ans.c_str());
    }
    return 0;
}