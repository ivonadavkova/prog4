#include <iostream>
using namespace std;

bool e_prost(long long broj) {
    if (broj < 2) {
        return false;
    }
    if (broj == 2 || broj == 3) {
        return true;
    }
    if (broj % 2 == 0 || broj % 3 == 0) {
        return false;
    }
    for (long long delitel = 5; delitel * delitel <= broj; delitel += 6) {
        if (broj % delitel == 0 || broj % (delitel + 2) == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int broj_testovi;
    cin >> broj_testovi;

    for (int t = 0; t < broj_testovi; t++) {
        long long n;
        cin >> n;

        for (long long prv = 2; prv <= n / 2; prv++) {
            long long vtor = n - prv;
            if (e_prost(prv) && e_prost(vtor)) {
                cout << n << " = " << prv << " + " << vtor << "\n";
                break;
            }
        }
    }

    return 0;
}
