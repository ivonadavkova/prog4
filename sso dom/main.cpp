
#include <cstring>
#include <cstdint>
#include <iostream>
#include <utility>

class SSOString {
private:
    static constexpr uint8_t HEAP_ZNAME = 0x80;
    static constexpr uint8_t DOLZINA_MASKA = 0x7F;
    static constexpr size_t MAL_KAPACITET = 14;

    struct HeapPrikaz {
        char* pokazuvac;
        uint32_t golemina;
        uint32_t kapacitet;
    };

    struct MalPrikaz {
        char niza[15];
        uint8_t meta;
    };

    union Memorija {
        HeapPrikaz heap;
        MalPrikaz mal;

        Memorija() {
            std::memset(this, 0, sizeof(Memorija));
        }
    } mem;

    bool e_na_heap() const noexcept {
        return (mem.mal.meta & HEAP_ZNAME) != 0;
    }

    void postavi_mala_dolzina(size_t dolzina) noexcept {
        mem.mal.meta = static_cast<uint8_t>(dolzina & DOLZINA_MASKA);
    }

    size_t mala_dolzina() const noexcept {
        return static_cast<size_t>(mem.mal.meta & DOLZINA_MASKA);
    }

    void inicijaliziraj_od_niza(const char* tekst, size_t dolzina) {
        if (dolzina <= MAL_KAPACITET) {
            std::memset(&mem, 0, sizeof(Memorija));
            if (dolzina > 0) {
                std::memcpy(mem.mal.niza, tekst, dolzina);
            }
            mem.mal.niza[dolzina] = '\0';
            postavi_mala_dolzina(dolzina);
        } else {
            size_t nov_kapacitet = dolzina * 2 + 1;
            char* nova_memorija = new char[nov_kapacitet + 1];
            std::memcpy(nova_memorija, tekst, dolzina);
            nova_memorija[dolzina] = '\0';

            mem.heap.pokazuvac = nova_memorija;
            mem.heap.golemina = static_cast<uint32_t>(dolzina);
            mem.heap.kapacitet = static_cast<uint32_t>(nov_kapacitet);
            mem.mal.meta |= HEAP_ZNAME;
        }
    }

public:
    SSOString(const char* tekst = "") {
        size_t dolzina = tekst ? std::strlen(tekst) : 0;
        inicijaliziraj_od_niza(tekst ? tekst : "", dolzina);
    }

    SSOString(const SSOString& drug) {
        inicijaliziraj_od_niza(drug.podatoci(), drug.size());
    }

    SSOString& operator=(const SSOString& drug) {
        if (this != &drug) {
            SSOString privremen(drug);
            zameni(privremen);
        }
        return *this;
    }

    ~SSOString() {
        if (e_na_heap()) {
            delete[] mem.heap.pokazuvac;
        }
    }

    void zameni(SSOString& drug) noexcept {
        Memorija pomosna = mem;
        mem = drug.mem;
        drug.mem = pomosna;
    }

    const char* podatoci() const noexcept {
        return e_na_heap() ? mem.heap.pokazuvac : mem.mal.niza;
    }

    char* podatoci() noexcept {
        return e_na_heap() ? mem.heap.pokazuvac : mem.mal.niza;
    }

    size_t size() const noexcept {
        return e_na_heap() ? static_cast<size_t>(mem.heap.golemina) : mala_dolzina();
    }

    size_t capacity() const noexcept {
        return e_na_heap() ? static_cast<size_t>(mem.heap.kapacitet) : MAL_KAPACITET;
    }

    char& operator[](size_t indeks) {
        return podatoci()[indeks];
    }

    const char& operator[](size_t indeks) const {
        return podatoci()[indeks];
    }

    SSOString operator+(const SSOString& desen) const {
        size_t dolzina1 = size();
        size_t dolzina2 = desen.size();
        size_t vkupno = dolzina1 + dolzina2;

        SSOString rezultat;
        if (vkupno <= MAL_KAPACITET) {
            if (dolzina1 > 0) std::memcpy(rezultat.mem.mal.niza, podatoci(), dolzina1);
            if (dolzina2 > 0) std::memcpy(rezultat.mem.mal.niza + dolzina1, desen.podatoci(), dolzina2);
            rezultat.mem.mal.niza[vkupno] = '\0';
            rezultat.postavi_mala_dolzina(vkupno);
        } else {
            if (rezultat.e_na_heap()) {
                delete[] rezultat.mem.heap.pokazuvac;
            }
            size_t nov_kapacitet = vkupno * 2 + 1;
            char* nova_memorija = new char[nov_kapacitet + 1];
            if (dolzina1 > 0) std::memcpy(nova_memorija, podatoci(), dolzina1);
            if (dolzina2 > 0) std::memcpy(nova_memorija + dolzina1, desen.podatoci(), dolzina2);
            nova_memorija[vkupno] = '\0';

            rezultat.mem.heap.pokazuvac = nova_memorija;
            rezultat.mem.heap.golemina = static_cast<uint32_t>(vkupno);
            rezultat.mem.heap.kapacitet = static_cast<uint32_t>(nov_kapacitet);
            rezultat.mem.mal.meta |= HEAP_ZNAME;
        }
        return rezultat;
    }

    friend std::ostream& operator<<(std::ostream& izlez, const SSOString& tekst) {
        return izlez << tekst.podatoci();
    }
};

static_assert(sizeof(SSOString) == 16, "SSOString mora da bide tocno 16 bajti");

int main() {
    std::cout << "Golemina na SSOString: " << sizeof(SSOString) << "B\n";

    SSOString prv("Hello");
    SSOString vtor(" World");
    SSOString spoen = prv + vtor;

    SSOString dolg = spoen + SSOString(" od SSO!");
    SSOString kopija = dolg;
    SSOString dodelen;
    dodelen = kopija;

    dodelen[0] = 'z';

    std::cout << "spoen: " << spoen << " | size=" << spoen.size() << " cap=" << spoen.capacity() << "\n";
    std::cout << "dolg: " << dolg << " | size=" << dolg.size() << " cap=" << dolg.capacity() << "\n";
    std::cout << "dodelen: " << dodelen << " | size=" << dodelen.size() << " cap=" << dodelen.capacity() << "\n";

    return 0;
}
