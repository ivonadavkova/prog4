#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#ifdef _WIN32
#include <cstdio>
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#endif

bool vnesiPrasanje(std::string& vlez) {
#ifdef _WIN32
    DWORD rezim;
    if (GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &rezim)) {
        if (_setmode(_fileno(stdin), _O_U16TEXT) == -1) return false;
        std::wstring prasanje;
        if (!std::getline(std::wcin, prasanje)) return false;
        if (prasanje.empty()) {
            vlez.clear();
            return true;
        }
        const int dolzina = static_cast<int>(prasanje.size());
        const int bajti = WideCharToMultiByte(CP_UTF8, 0, prasanje.data(), dolzina, nullptr, 0, nullptr, nullptr);
        if (bajti == 0) return false;
        vlez.resize(bajti);
        return WideCharToMultiByte(CP_UTF8, 0, prasanje.data(), dolzina, vlez.data(), bajti, nullptr, nullptr) != 0;
    }
#endif
    if (!std::getline(std::cin, vlez)) return false;
    if (!vlez.empty() && vlez.back() == '\r') vlez.pop_back();
    return true;
}

bool normalizirajMakedonski(std::string_view tekst, std::string& izlez) {
    constexpr std::string_view mali = "абвгдѓежзѕијклљмнњопрстќуфхцчџш";
    constexpr std::string_view golemi = "АБВГДЃЕЖЗЅИЈКЛЉМНЊОПРСТЌУФХЦЧЏШ";
    if (tekst.size() % 2 != 0) return false;

    izlez.clear();
    izlez.reserve(tekst.size() / 2);
    for (std::size_t i = 0; i < tekst.size(); i += 2) {
        std::string_view bukva = tekst.substr(i, 2);
        auto pozicija = mali.find(bukva);
        if (pozicija == std::string_view::npos) pozicija = golemi.find(bukva);
        if (pozicija == std::string_view::npos || pozicija % 2 != 0) return false;
        izlez.push_back(static_cast<char>(1 + pozicija / 2));
    }
    return true;
}

std::vector<std::size_t> presmetajLps(std::string_view sablon) {
    std::vector<std::size_t> lps(sablon.size(), 0);
    for (std::size_t i = 1, sovpadnati = 0; i < sablon.size(); ++i) {
        while (sovpadnati > 0 && sablon[i] != sablon[sovpadnati]) {
            sovpadnati = lps[sovpadnati - 1];
        }
        if (sablon[i] == sablon[sovpadnati]) ++sovpadnati;
        lps[i] = sovpadnati;
    }
    return lps;
}

bool kmpPrebaruvanje(std::string_view tekst, std::string_view sablon, const std::vector<std::size_t>& lps) {
    if (sablon.empty()) return true;
    if (tekst.size() < sablon.size()) return false;

    std::size_t sovpadnati = 0;
    for (char bukva : tekst) {
        while (sovpadnati > 0 && bukva != sablon[sovpadnati]) {
            sovpadnati = lps[sovpadnati - 1];
        }
        if (bukva == sablon[sovpadnati] && ++sovpadnati == sablon.size()) {
            return true;
        }
    }
    return false;
}

struct Zbor {
    std::string_view ime, vid, definicija, osnova;
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const Zbor zborovi[] = {
        {"теле", "именка", "Младенче на крава.", ""},
        {"телевизор", "именка", "Уред за прикажување телевизиска програма.", ""},
        {"Телеграм", "сопствена именка", "Апликација за размена на пораки.", ""},
        {"телеграма", "именка", "Порака пренесена преку телеграф.", ""},
        {"телефон", "именка", "Уред за разговор на далечина.", ""},
        {"телефонира", "глагол", "Разговара по телефон.", ""},
        {"телефонски", "придавка", "Кој се однесува на телефон.", ""},
        {"телиња", "именка", "Множина од „теле“.", "теле"}
    };

    std::string vlez;
    std::cout << "Внеси најмалку 4 македонски букви: " << std::flush;
    if (!vnesiPrasanje(vlez)) return 0;

    std::string sablon;
    if (!normalizirajMakedonski(vlez, sablon)) {
        std::cout << "Внесот содржи невалидни знаци (користи само македонски букви).\n";
        return 0;
    }
    if (sablon.size() < 4) {
        std::cout << "Потребни се најмалку 4 македонски букви.\n";
        return 0;
    }

    const auto lps = presmetajLps(sablon);
    bool pronajdeno = false;
    std::string bafer;

    for (const auto& zbor : zborovi) {
        bool sovpagaIme = normalizirajMakedonski(zbor.ime, bafer) && kmpPrebaruvanje(bafer, sablon, lps);
        bool sovpagaOsnova = !zbor.osnova.empty() && normalizirajMakedonski(zbor.osnova, bafer) && kmpPrebaruvanje(bafer, sablon, lps);
        if (sovpagaIme || sovpagaOsnova) {
            std::cout << zbor.ime << " (" << zbor.vid << ") — " << zbor.definicija << '\n';
            pronajdeno = true;
        }
    }

    if (!pronajdeno) std::cout << "Нема резултати.\n";
}
