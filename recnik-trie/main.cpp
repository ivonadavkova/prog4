#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cctype>
#include <cwctype>

#ifdef _WIN32
#include <windows.h>

static std::string citajLinijaUTF8() {
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (hIn != INVALID_HANDLE_VALUE && GetConsoleMode(hIn, &mode)) {
        wchar_t wbuf[1024];
        DWORD wread = 0;
        if (ReadConsoleW(hIn, wbuf, 1023, &wread, nullptr) && wread > 0) {
            wbuf[wread] = L'\0';
            std::wstring ws(wbuf);
            while (!ws.empty() && (ws.back() == L'\r' || ws.back() == L'\n')) {
                ws.pop_back();
            }
            if (ws.empty()) return "";
            int len = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, nullptr, 0, nullptr, nullptr);
            if (len > 1) {
                std::string out(len - 1, '\0');
                WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, &out[0], len, nullptr, nullptr);
                return out;
            }
            return "";
        }
    }

    std::string line;
    if (!std::getline(std::cin, line)) return "";
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}

static std::string win1251VoUTF8(const std::string& s) {
    if (s.empty()) return "";
    int wlen = MultiByteToWideChar(1251, 0, s.c_str(), static_cast<int>(s.size()), nullptr, 0);
    if (wlen <= 0) return s;
    std::wstring ws(wlen, L'\0');
    MultiByteToWideChar(1251, 0, s.c_str(), static_cast<int>(s.size()), &ws[0], wlen);

    int ulen = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), wlen, nullptr, 0, nullptr, nullptr);
    if (ulen <= 0) return s;
    std::string out(ulen, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), wlen, &out[0], ulen, nullptr, nullptr);
    return out;
}
#else
static std::string citajLinijaUTF8() {
    std::string line;
    if (!std::getline(std::cin, line)) return "";
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}

static std::string win1251VoUTF8(const std::string& s) {
    return s;
}
#endif

static std::wstring utf8VoWide(const std::string& s) {
    if (s.empty()) return L"";
#ifdef _WIN32
    int wlen = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), nullptr, 0);
    if (wlen <= 0) return L"";
    std::wstring ws(wlen, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), &ws[0], wlen);
    return ws;
#else
    std::wstring ws;
    for (unsigned char c : s) {
        ws.push_back(static_cast<wchar_t>(c));
    }
    return ws;
#endif
}

static std::wstring maliBukviWide(const std::string& s) {
    std::wstring ws = utf8VoWide(s);
    for (wchar_t& wc : ws) {
        wc = std::towlower(wc);
    }
    return ws;
}

struct TrieJazol {
    std::unordered_map<wchar_t, int> deca;
    std::vector<int> indeksiNaZborovi;
};

class TrieRecnik {
private:
    std::vector<TrieJazol> jazli;

public:
    TrieRecnik() {
        jazli.reserve(400000);
        jazli.emplace_back(); // koren (indeks 0)
    }

    void dodadiZbor(const std::wstring& zborMali, int indeksVoLista) {
        int tekoven = 0;
        for (wchar_t wc : zborMali) {
            auto it = jazli[tekoven].deca.find(wc);
            if (it == jazli[tekoven].deca.end()) {
                int novIndeks = static_cast<int>(jazli.size());
                jazli.emplace_back();
                jazli[tekoven].deca[wc] = novIndeks;
                tekoven = novIndeks;
            } else {
                tekoven = it->second;
            }
        }
        jazli[tekoven].indeksiNaZborovi.push_back(indeksVoLista);
    }

    void soberiPodPrefiks(int jazolIndeks, std::vector<int>& rezultati) const {
        const TrieJazol& j = jazli[jazolIndeks];
        for (int idx : j.indeksiNaZborovi) {
            rezultati.push_back(idx);
        }
        for (const auto& par : j.deca) {
            soberiPodPrefiks(par.second, rezultati);
        }
    }

    std::vector<int> prebarajPrefiks(const std::wstring& prefiksMali) const {
        int tekoven = 0;
        for (wchar_t wc : prefiksMali) {
            auto it = jazli[tekoven].deca.find(wc);
            if (it == jazli[tekoven].deca.end()) {
                return {};
            }
            tekoven = it->second;
        }
        std::vector<int> rezultati;
        soberiPodPrefiks(tekoven, rezultati);
        return rezultati;
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    const std::string imeNaFajl = "mk_MK.dic";
    std::ifstream fajl(imeNaFajl, std::ios::binary);

    if (!fajl.is_open()) {
        std::cerr << "Грешка: Не може да се отвори фајлот '" << imeNaFajl << "'.\n";
        return 1;
    }

    std::vector<std::string> zborovi;
    zborovi.reserve(270000);

    TrieRecnik trie;

    std::string linija;
    bool prvRed = true;

    while (std::getline(fajl, linija)) {
        if (!linija.empty() && linija.back() == '\r') {
            linija.pop_back();
        }

        if (prvRed && linija.size() >= 3 &&
            static_cast<unsigned char>(linija[0]) == 0xEF &&
            static_cast<unsigned char>(linija[1]) == 0xBB &&
            static_cast<unsigned char>(linija[2]) == 0xBF) {
            linija.erase(0, 3);
        }

        if (linija.empty()) continue;

        if (prvRed) {
            prvRed = false;
            bool eBroj = true;
            for (unsigned char c : linija) {
                if (!std::isdigit(c)) {
                    eBroj = false;
                    break;
                }
            }
            if (eBroj) continue;
        }

        std::string zborUTF8 = win1251VoUTF8(linija);
        int idx = static_cast<int>(zborovi.size());
        zborovi.push_back(zborUTF8);
        trie.dodadiZbor(maliBukviWide(zborUTF8), idx);
    }
    fajl.close();

    std::cout << "Успешно вчитани " << zborovi.size() << " зборови во Trie!\n";
    std::cout << "Внеси ги првите букви (или 'излез' за крај):\n\n";

    while (true) {
        std::cout << "Префикс: ";
        std::string prefiks = citajLinijaUTF8();

        std::wstring prefiksMali = maliBukviWide(prefiks);
        if (prefiksMali == L"излез" || prefiksMali == L"izlez") {
            break;
        }

        if (prefiksMali.empty()) continue;

        std::vector<int> sovpaganja = trie.prebarajPrefiks(prefiksMali);
        int najdeni = static_cast<int>(sovpaganja.size());

        if (najdeni == 0) {
            std::cout << "Нема зборови што започнуваат на \"" << prefiks << "\".\n";
        } else {
            for (int idx : sovpaganja) {
                std::cout << " - " << zborovi[idx] << '\n';
            }
            std::cout << "Вкупно најдени: " << najdeni << "\n";
        }
        std::cout << '\n';
    }

    return 0;
}