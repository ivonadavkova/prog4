#include <iostream>
#include <string>
#include <vector>
using namespace std;
using ll = long long;

const int B = 31, M = 101;

void presmetaj_hes(string &tekst, vector<ll> &hes, vector<int> &stepeni) {
    int znak_i, dolzina = tekst.length();
    hes.resize(dolzina, 0);
    stepeni.resize(dolzina, 1);

    hes[0] = (tekst[0] - 'a' + 1) % M;
    stepeni[0] = 1;

    for (int i = 1; i < dolzina; i++) {
        znak_i = static_cast<int>(tekst[i]) - 96;
        hes[i] = (hes[i - 1] * B + znak_i) % M;
        stepeni[i] = (stepeni[i - 1] * B) % M;
    }
}

ll zemi_prefiks_hes(vector<ll> &hes, vector<int> &stepeni, int lev, int desen) {
    if (lev == 0) return hes[desen];
    ll rezultat = (hes[desen] - hes[lev - 1] * stepeni[desen - lev + 1]) % M;
    return rezultat < 0 ? rezultat + M : rezultat;
}

int najdi_sovpaganje(string &tekst, string &obrazec) {
    int dolzina_tekst = tekst.length(), dolzina_obrazec = obrazec.length();
    if (dolzina_tekst < dolzina_obrazec) return -1;

    vector<ll> HES, OBRAZEC_HES;
    vector<int> STEPENI, OBRAZEC_STEPENI;

    presmetaj_hes(tekst, HES, STEPENI);
    presmetaj_hes(obrazec, OBRAZEC_HES, OBRAZEC_STEPENI);

    ll cel = OBRAZEC_HES[dolzina_obrazec - 1];

    for (int i = 0; (i + dolzina_obrazec) <= dolzina_tekst; i++) {
        ll hes_i = zemi_prefiks_hes(HES, STEPENI, i, i + dolzina_obrazec - 1);

        if (hes_i == cel) {
            string podniza = tekst.substr(i, dolzina_obrazec);
            if (obrazec == podniza) return i;
        }
    }

    return -1;
}

int main() {
    string tekst = "abekabcugf", obrazec = "abc";

    cout << najdi_sovpaganje(tekst, obrazec);

    return 0;
}
