#include <iostream>
using namespace std;

int broj_prosti_deliteli(int broj) {
    int brojac = 0;
    int pomosen = broj;

    for (int delitel = 2; delitel * delitel <= pomosen; delitel++) {
        if (pomosen % delitel == 0) {
            brojac++;
            while (pomosen % delitel == 0) {
                pomosen = pomosen / delitel;
            }
        }
    }

    if (pomosen > 1) {
        brojac++;
    }

    return brojac;
}

int main() {
    int n;
    cin >> n;

    int vkupno_recisi_prosti = 0;

    for (int i = 1; i <= n; i++) {
        if (broj_prosti_deliteli(i) == 2) {
            vkupno_recisi_prosti++;
        }
    }

    cout << vkupno_recisi_prosti << "\n";

    return 0;
}
