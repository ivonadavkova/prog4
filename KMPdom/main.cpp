#include <iostream>
#include <vector>
using namespace std;

vector<int> presmetaj_lps(const string &obrazec) {
    vector<int> lps(obrazec.size(), 0);
    int dolzina = 0, i = 1;

    while (i < obrazec.size()) {
        if (obrazec[i] == obrazec[dolzina]) {
            dolzina++;
            lps[i] = dolzina;
            i++;
        } else {
            if (dolzina != 0) {
                dolzina = lps[dolzina - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

vector<int> kmp(const string &tekst, const string &obrazec) {
    vector<int> rezultati;
    if (obrazec.size() == 0) return rezultati;

    vector<int> lps = presmetaj_lps(obrazec);
    int i = 0, j = 0;
    while (i < tekst.size()) {
        if (tekst[i] == obrazec[j]) {
            i++;
            j++;
            if (j == obrazec.size()) {
                rezultati.push_back(i - j);
                j = lps[j - 1];
            }
        } else {
            if (j > 0) j = lps[j - 1];
            else i++;
        }
    }

    return rezultati;
}

int main() {
    string vlez = "AABAACAADAABAABA", obrazec = "AABA";

    vector<int> izlez = kmp(vlez, obrazec);
    for (int element : izlez) cout << element << " ";

    return 0;
}
