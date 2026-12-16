#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Taom {
    string nomi;
    string oshxonaTuri; // "Milliy" yoki "Yevropa"
    int narx;
};

struct Xona {
    int raqam;
    string toifa;          // "Ekonom" yoki "Lyuks"
    int narx;
    string mehmon;
    string telefon;
    int kun;
    long long umumiyHisob;
    long long tolanganSum;
    int bepulIshlatildi;
};

struct TarixYozuv {
    string sana;
    int raqam;
    string toifa;
    string mehmon;
    string telefon;
    int kun;
    long long jamiSumma;
    string holat;
};

struct TolovYozuv {
    string chekId;
    string sana;
    int raqam;
    string mehmon;
    string tolovTuri;
    long long summa;
};

// Rang kodlari
string R_RESET  = "\033[0m";
string R_GREEN  = "\033[1;32m";
string R_RED    = "\033[1;31m";
string R_YELLOW = "\033[1;33m";
string R_CYAN   = "\033[1;36m";
string R_PURPLE = "\033[1;35m";
string R_BOLD   = "\033[1m";

bool tungiRejim = true;
string joriyRol = ""; // "ADMIN" yoki "MIJOZ"

long long kassaNaqd    = 0;
long long kassaKarta   = 0;
long long kassaOnlayn  = 0;
long long kassaBank    = 0;

const long long BAZA_HAFTALIK = 2500000;
const long long BAZA_OYLIK    = 11000000;
const long long BAZA_YILLIK   = 135000000;

vector<TarixYozuv> mijozlarTarixi;
vector<TolovYozuv> tolovlarTarixi;

// 4 TA BO'LIMLI RESTORAN MENYUSI (32 TA MILLIY VA YEVROPA TAOMLARI)
vector<Taom> asosiyTaomlar = {
    {"To'y oshi (salat va non bilan)", "Milliy", 45000},
    {"Qozon kabob (garnir bilan)", "Milliy", 75000},
    {"Manti (5 dona, qaymoq bilan)", "Milliy", 35000},
    {"Qiyma va jaz shashlik (2 six)", "Milliy", 65000},
    {"Norin (qazi va sho'rva bilan)", "Milliy", 48000},
    {"Ribeye Steyk (qora murchli sous)", "Yevropa", 120000},
    {"Italiya Karbonara pastasi", "Yevropa", 55000},
    {"Grilda pishirilgan Losos balig'i", "Yevropa", 95000}
};

vector<Taom> salatlar = {
    {"Achichuk (yangi pomidor-bodring)", "Milliy", 18000},
    {"Bahor salati (ko'katlar bilan)", "Milliy", 20000},
    {"Suzmali baqlajon salati", "Milliy", 25000},
    {"Sezar salati (tovuq go'shti bilan)", "Yevropa", 38000},
    {"Grek salati (Feta pishlog'i bilan)", "Yevropa", 34000},
    {"Kapreze (Motsarella va rayhon)", "Yevropa", 40000},
    {"Issiq mol go'shtli salat", "Yevropa", 48000},
    {"Tunets balig'i va avokado salati", "Yevropa", 52000}
};

vector<Taom> ichimliklar = {
    {"Ko'k choy (limon va novvot bilan)", "Milliy", 10000},
    {"Qora choy (bergamotli)", "Milliy", 10000},
    {"Muzdek Ayron (rayhonli)", "Milliy", 12000},
    {"Kapuchino (italyan qahvasi)", "Yevropa", 22000},
    {"Latte Makiyato", "Yevropa", 24000},
    {"Amerikano", "Yevropa", 18000},
    {"Yangi siqilgan apelsin sharbati", "Yevropa", 28000},
    {"Klassik Moxito (yalpiz va laym)", "Yevropa", 26000}
};

vector<Taom> shirinliklar = {
    {"Chak-chak (asal va yong'oqli)", "Milliy", 22000},
    {"Pistali Samarqand holvasi", "Milliy", 20000},
    {"Tiramisu (klassik italyan)", "Yevropa", 36000},
    {"Shokoladli fondan (muzqaymoq bilan)", "Yevropa", 42000},
    {"Nyu-York Chizkeyk", "Yevropa", 38000},
    {"Asalli Medovik torti", "Yevropa", 30000},
    {"Napoleon torti", "Yevropa", 32000},
    {"Fransuzcha shokoladli kruassan", "Yevropa", 25000}
};

string hozirgiSana() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[30];
    strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M", ltm);
    return string(buf);
}

void ekranTozala() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void rejimAlmashtir() {
    tungiRejim = !tungiRejim;
#ifdef _WIN32
    if (tungiRejim) system("color 0F");
    else system("color F0");
#endif
    ekranTozala();
    cout << (tungiRejim ? "[Tungi rejim (Dark Mode) yoqildi]\n" : "[Kunduzgi rejim (Light Mode) yoqildi]\n");
}

void faylgaSaqlash(const vector<Xona>& xonalar) {
    ofstream f1("grand_hotel_v10.txt");
    if (f1.is_open()) {
        f1 << kassaNaqd << " " << kassaKarta << " " << kassaOnlayn << " " << kassaBank << "\n";
        for (const auto& x : xonalar) {
            f1 << x.raqam << "|" << x.toifa << "|" << x.narx << "|" << x.mehmon << "|" << x.telefon << "|"
               << x.kun << "|" << x.umumiyHisob << "|" << x.tolanganSum << "|" << x.bepulIshlatildi << "\n";
        }
        f1.close();
    }
    ofstream f2("mijozlar_tarixi.txt");
    if (f2.is_open()) {
        for (const auto& t : mijozlarTarixi) {
            f2 << t.sana << "|" << t.raqam << "|" << t.toifa << "|" << t.mehmon << "|" << t.telefon << "|"
               << t.kun << "|" << t.jamiSumma << "|" << t.holat << "\n";
        }
        f2.close();
    }
    ofstream f3("tolovlar_tarixi.txt");
    if (f3.is_open()) {
        for (const auto& p : tolovlarTarixi) {
            f3 << p.chekId << "|" << p.sana << "|" << p.raqam << "|" << p.mehmon << "|"
               << p.tolovTuri << "|" << p.summa << "\n";
        }
        f3.close();
    }
}

void fayldanYuklash(vector<Xona>& xonalar) {
    ifstream f1("grand_hotel_v10.txt");
    if (f1.is_open()) {
        f1 >> kassaNaqd >> kassaKarta >> kassaOnlayn >> kassaBank;
        string satr;
        getline(f1, satr);
        int idx = 0;
        while (getline(f1, satr) && idx < (int)xonalar.size()) {
            vector<string> q;
            size_t start = 0, end;
            while ((end = satr.find('|', start)) != string::npos) {
                q.push_back(satr.substr(start, end - start));
                start = end + 1;
            }
            q.push_back(satr.substr(start));
            if (q.size() == 9) {
                xonalar[idx].raqam = stoi(q[0]);
                xonalar[idx].toifa = q[1];
                xonalar[idx].narx = stoi(q[2]);
                xonalar[idx].mehmon = q[3];
                xonalar[idx].telefon = q[4];
                xonalar[idx].kun = stoi(q[5]);
                xonalar[idx].umumiyHisob = stoll(q[6]);
                xonalar[idx].tolanganSum = stoll(q[7]);
                xonalar[idx].bepulIshlatildi = stoi(q[8]);
                idx++;
            }
        }
        f1.close();
    }
}

// KIRISH EKRANI (1 - MIJOZ TO'G'RIDAN-TO'G'RI KIRADI, 2 - ADMIN PAROL BILAN)
bool kirishEkrani() {
    while (true) {
        cout << R_CYAN << "\n=========================================================================================\n";
        cout << "                    GRAND HOTEL & RESTAURANT v10.0 — ASOSIY KIRISH                       \n";
        cout << "=========================================================================================\n" << R_RESET;
        cout << " [1] Mijoz bo'limi (Ro'yxatdan o'tmasdan to'g'ridan-to'g'ri kirish)\n";
        cout << " [2] Admin / Resepshn bo'limi (Parol bilan kirish)\n";
        cout << " [0] Dasturdan chiqish\n";
        cout << "-----------------------------------------------------------------------------------------\n";
        cout << "Tanlovingiz: ";

        int tanlov;
        if (!(cin >> tanlov)) {
            if (cin.eof()) return false;
            cin.clear(); cin.ignore(1000, '\n');
            cout << R_RED << "Xato: 0, 1 yoki 2 ni kiriting!\n" << R_RESET;
            continue;
        }

        if (tanlov == 0) return false;

        if (tanlov == 1) {
            joriyRol = "MIJOZ";
            cout << R_GREEN << "\nXush kelibsiz! Mijoz bo'limiga muvaffaqiyatli kirdingiz.\n" << R_RESET;
            return true;
        } else if (tanlov == 2) {
            string login, parol;
            cout << "\nAdmin Login (admin): ";
            cin >> login;
            cout << "Admin Parol (1234): ";
            cin >> parol;
            if (login == "admin" && parol == "1234") {
                joriyRol = "ADMIN";
                cout << R_GREEN << "\nAdmin paneliga muvaffaqiyatli kirdingiz!\n" << R_RESET;
                return true;
            } else {
                cout << R_RED << "Login yoki parol xato! Qaytadan urinib ko'ring.\n" << R_RESET;
            }
        } else {
            cout << R_RED << "Noto'g'ri tanlov!\n" << R_RESET;
        }
    }
}

void bannerChiz() {
    cout << R_CYAN << "=========================================================================================\n";
    cout << "     GRAND HOTEL & RESTAURANT v10.0  |  Faol bo'lim: " << joriyRol << "\n";
    cout << "=========================================================================================\n" << R_RESET;

    if (joriyRol == "ADMIN") {
        long long jami = kassaNaqd + kassaKarta + kassaOnlayn + kassaBank;
        cout << "     Rejim: " << (tungiRejim ? "Tungi" : "Kunduzgi")
             << " | Jami Kassa: " << R_GREEN << jami << " so'm" << R_RESET
             << " (Naqd: " << kassaNaqd << " | Karta: " << kassaKarta
             << " | Onlayn: " << kassaOnlayn << " | Bank: " << kassaBank << ")\n";
        cout << "-----------------------------------------------------------------------------------------\n";
    }
}

// 1. Xonalar ro'yxati (Mijozga faqat bo'sh xonalar, Adminga hammasi)
void xonalarRoyxati(const vector<Xona>& xonalar) {
    cout << "\n+------+--------+----------+------------------+-------+--------------+--------------+\n";
    cout << "| Xona | Toifa  | Narx/kun | Holati / Mehmon  | Mudat | Bepul ovqat  | Qarz         |\n";
    cout << "+------+--------+----------+------------------+-------+--------------+--------------+\n";
    for (const auto& x : xonalar) {
        if (joriyRol == "MIJOZ" && !x.mehmon.empty()) continue;

        string tRang = (x.toifa == "Lyuks") ? R_YELLOW : R_CYAN;
        string ovqat = (x.toifa == "Lyuks") ? "3 mahal/kun" : "1 mahal(ert)";
        cout << "| " << left << setw(4) << x.raqam
             << " | " << tRang << setw(6) << x.toifa << R_RESET
             << " | " << setw(8) << x.narx << " | ";

        if (x.mehmon.empty()) {
            cout << R_GREEN << setw(16) << "BO'SH" << R_RESET
                 << " | " << setw(5) << "-"
                 << " | " << setw(12) << ovqat
                 << " | " << setw(12) << "-" << " |\n";
        } else {
            long long qarz = max(0LL, x.umumiyHisob - x.tolanganSum);
            cout << R_RED << setw(16) << x.mehmon.substr(0, 16) << R_RESET
                 << " | " << setw(2) << x.kun << " k."
                 << " | " << setw(12) << ovqat
                 << " | " << setw(12) << qarz << " |\n";
        }
    }
    cout << "+------+--------+----------+------------------+-------+--------------+--------------+\n";
}

// 2. Xona band qilish
void xonaBandQilish(vector<Xona>& xonalar) {
    int raqam, kun;
    string ism, tel, promo;
    cout << "\nXona raqami (101-108 Ekonom | 109-115 Lyuks): ";
    if (!(cin >> raqam) || raqam < 101 || raqam > 115) {
        cin.clear(); cin.ignore(1000, '\n');
        cout << R_RED << "Bunday xona yo'q!\n" << R_RESET;
        return;
    }
    int idx = raqam - 101;
    if (!xonalar[idx].mehmon.empty()) {
        cout << R_RED << "Bu xona allaqachon band!\n" << R_RESET;
        return;
    }

    cout << "Mehmon ismi: ";
    cin.ignore();
    getline(cin, ism);
    if (ism.empty()) return;

    cout << "Telefon raqami (masalan +998901234567): ";
    cin >> tel;

    cout << "Necha kunga (5+ kunga avtomatik 10% chegirma): ";
    if (!(cin >> kun) || kun < 1) { cin.clear(); cin.ignore(1000, '\n'); return; }

    cout << "Promo-kod bormi? (GRAND15 yoki yo'q bo'lsa 0): ";
    cin >> promo;

    long long asosiy = (long long)xonalar[idx].narx * kun;
    int chegirma = (kun >= 5 ? 10 : 0) + ((promo == "GRAND15" || promo == "VIP") ? 15 : 0);
    long long yakuniy = asosiy - (asosiy * chegirma / 100);

    xonalar[idx].mehmon = ism;
    xonalar[idx].telefon = tel;
    xonalar[idx].kun = kun;
    xonalar[idx].umumiyHisob = yakuniy;
    xonalar[idx].tolanganSum = 0;
    xonalar[idx].bepulIshlatildi = 0;
    faylgaSaqlash(xonalar);

    cout << R_GREEN << "\n[OK] Xona " << raqam << " (" << xonalar[idx].toifa << ") " << ism
         << " nomiga " << kun << " kunga band qilindi! Jami: " << yakuniy << " so'm\n" << R_RESET;
}

// 3. Muddatni UZAYTIRISH yoki KAMAYTIRISH
void muddatOzgartirish(vector<Xona>& xonalar) {
    int raqam;
    cout << "\nMuddati o'zgartiriladigan band xona raqami: ";
    if (!(cin >> raqam) || raqam < 101 || raqam > 115) { cin.clear(); cin.ignore(1000, '\n'); return; }
    int idx = raqam - 101;
    if (xonalar[idx].mehmon.empty()) {
        cout << R_RED << "Bu xona hozir bo'sh!\n" << R_RESET;
        return;
    }

    cout << "Mehmon: " << xonalar[idx].mehmon << " | Hozirgi muddat: " << xonalar[idx].kun << " kun\n";
    cout << " [1] Muddatni UZAYTIRISH (+ kun)   [2] Muddatni KAMAYTIRISH (- kun)\nTanlov: ";
    int t, ozg;
    cin >> t;
    cout << "Necha kunga?: ";
    cin >> ozg;
    if (ozg < 1) return;

    if (t == 1) {
        xonalar[idx].kun += ozg;
        xonalar[idx].umumiyHisob += (long long)xonalar[idx].narx * ozg;
        cout << R_GREEN << "[OK] Muddat +" << ozg << " kunga uzaytirildi (Jami: " << xonalar[idx].kun << " kun).\n" << R_RESET;
    } else if (t == 2) {
        if (xonalar[idx].kun - ozg < 1) {
            cout << R_RED << "Kamida 1 kun qolishi kerak!\n" << R_RESET;
            return;
        }
        xonalar[idx].kun -= ozg;
        xonalar[idx].umumiyHisob = max(0LL, xonalar[idx].umumiyHisob - (long long)xonalar[idx].narx * ozg);
        cout << R_YELLOW << "[OK] Muddat -" << ozg << " kunga kamaytirildi (Jami: " << xonalar[idx].kun << " kun).\n" << R_RESET;
    }
    faylgaSaqlash(xonalar);
}

// 4. 4 XIL TO'LOV BO'LIMI
void tolovBolimi(vector<Xona>& xonalar) {
    int raqam;
    cout << "\nXona raqamini kiriting (101-115): ";
    if (!(cin >> raqam) || raqam < 101 || raqam > 115) { cin.clear(); cin.ignore(1000, '\n'); return; }
    int idx = raqam - 101;
    if (xonalar[idx].mehmon.empty()) {
        cout << R_RED << "Bu xona bo'sh!\n" << R_RESET;
        return;
    }

    long long qarz = max(0LL, xonalar[idx].umumiyHisob - xonalar[idx].tolanganSum);
    cout << "Mehmon: " << xonalar[idx].mehmon << " | Qolgan qarz: " << R_RED << qarz << " so'm\n" << R_RESET;
    if (qarz == 0) {
        cout << R_GREEN << "Qarz to'liq to'langan!\n" << R_RESET;
        return;
    }

    cout << " [1] Naqd pul   [2] Plastik karta   [3] Payme / Click / Uzum   [4] Bank o'tkazmasi (STIR)\nTanlov: ";
    int usul;
    cin >> usul;

    long long summa;
    cout << "To'lanadigan summani kiriting: ";
    cin >> summa;
    if (summa <= 0) return;

    long long qaytim = (summa > qarz) ? (summa - qarz) : 0;
    if (summa > qarz) summa = qarz;

    string usulNomi;
    if (usul == 1) {
        usulNomi = "Naqd pul";
        kassaNaqd += summa;
        if (qaytim > 0) cout << R_YELLOW << "Qaytim: " << qaytim << " so'm\n" << R_RESET;
    } else if (usul == 2) {
        string k4;
        cout << "Karta oxirgi 4 raqami: ";
        cin >> k4;
        usulNomi = "Karta (*" + k4 + ")";
        kassaKarta += summa;
    } else if (usul == 3) {
        string inv = "GH-" + to_string(1000 + rand() % 9000);
        cout << R_PURPLE << "[To'lov cheki #" << inv << "] Tasdiqlash uchun 1 bosing: " << R_RESET;
        int ok; cin >> ok;
        if (ok != 1) return;
        usulNomi = "Payme/Click (" + inv + ")";
        kassaOnlayn += summa;
    } else if (usul == 4) {
        string stir;
        cout << "Tashkilot STIR (INN): ";
        cin >> stir;
        usulNomi = "Bank (STIR:" + stir + ")";
        kassaBank += summa;
    } else return;

    xonalar[idx].tolanganSum += summa;
    string chekId = "CHK-" + to_string(10000 + rand() % 89999);
    tolovlarTarixi.push_back({chekId, hozirgiSana(), raqam, xonalar[idx].mehmon, usulNomi, summa});
    faylgaSaqlash(xonalar);
    cout << R_GREEN << "[OK] To'lov qabul qilindi! Chek ID: #" << chekId << "\n" << R_RESET;
}

// 5. Restoran menyusi (32 ta taom, 4 bo'lim)
void oshxonaBolimi(vector<Xona>& xonalar) {
    int raqam;
    cout << "\nBuyurtma berayotgan band xona raqami: ";
    if (!(cin >> raqam) || raqam < 101 || raqam > 115) { cin.clear(); cin.ignore(1000, '\n'); return; }
    int idx = raqam - 101;
    if (xonalar[idx].mehmon.empty()) {
        cout << R_RED << "Bu xona bo'sh!\n" << R_RESET;
        return;
    }

    int jamiLimit = xonalar[idx].kun * ((xonalar[idx].toifa == "Lyuks") ? 3 : 1);
    int qolganLimit = max(0, jamiLimit - xonalar[idx].bepulIshlatildi);

    cout << "\n [1] Asosiy taomlar   [2] Salatlar   [3] Ichimliklar   [4] Shirinliklar\nBo'lim: ";
    int b; cin >> b;
    if (b < 1 || b > 4) return;

    vector<Taom>* menyu = (b == 1) ? &asosiyTaomlar : (b == 2) ? &salatlar : (b == 3) ? &ichimliklar : &shirinliklar;
    for (int i = 0; i < (int)menyu->size(); i++) {
        cout << " [" << (i + 1) << "] " << left << setw(38) << (*menyu)[i].nomi
             << " | " << setw(8) << (*menyu)[i].oshxonaTuri << " | " << (*menyu)[i].narx << " so'm\n";
    }
    cout << "Taom raqami: ";
    int t; cin >> t;
    if (t < 1 || t > (int)menyu->size()) return;
    Taom tanlangan = (*menyu)[t - 1];

    bool bepul = false;
    if (xonalar[idx].toifa == "Lyuks" && qolganLimit > 0) bepul = true;
    else if (xonalar[idx].toifa == "Ekonom" && qolganLimit > 0) {
        cout << "Ertalabki bepul nonushta hisobidanmi? (1 - Ha, 0 - Pullik): ";
        int e; cin >> e;
        if (e == 1) bepul = true;
    }

    if (bepul) {
        xonalar[idx].bepulIshlatildi++;
        cout << R_GREEN << "[OK] " << tanlangan.nomi << " — BEPUL tarif hisobidan qabul qilindi!\n" << R_RESET;
    } else {
        xonalar[idx].umumiyHisob += tanlangan.narx;
        cout << R_YELLOW << "+" << tanlangan.narx << " so'm xona hisobiga qo'shildi!\n" << R_RESET;
    }
    faylgaSaqlash(xonalar);
}

// 6. Xonani bo'shatish (Admin)
void xonaBoshatish(vector<Xona>& xonalar) {
    int raqam;
    cout << "\nBo'shatiladigan xona raqami: ";
    cin >> raqam;
    if (raqam < 101 || raqam > 115 || xonalar[raqam - 101].mehmon.empty()) return;
    int idx = raqam - 101;
    long long qarz = max(0LL, xonalar[idx].umumiyHisob - xonalar[idx].tolanganSum);

    mijozlarTarixi.push_back({
        hozirgiSana(), raqam, xonalar[idx].toifa, xonalar[idx].mehmon,
        xonalar[idx].telefon, xonalar[idx].kun, xonalar[idx].umumiyHisob,
        (qarz == 0 ? "To'langan" : "Qarz: " + to_string(qarz))
    });

    xonalar[idx].mehmon = ""; xonalar[idx].telefon = ""; xonalar[idx].kun = 0;
    xonalar[idx].umumiyHisob = 0; xonalar[idx].tolanganSum = 0; xonalar[idx].bepulIshlatildi = 0;
    faylgaSaqlash(xonalar);
    cout << R_GREEN << "[OK] Xona " << raqam << " bo'shatildi va arxivga yozildi!\n" << R_RESET;
}

// 7. Mijozlar tarixi va To'lovlar tarixi (Admin)
void tarixlarBolimi() {
    cout << "\n [1] Mijozlar tarixi (Arxiv)   [2] To'lovlar tarixi (Kassa jurnali)\nTanlov: ";
    int t; cin >> t;
    if (t == 1) {
        for (const auto& m : mijozlarTarixi) {
            cout << m.sana << " | Xona " << m.raqam << " | " << m.mehmon << " (" << m.telefon << ") | "
                 << m.jamiSumma << " so'm | " << m.holat << "\n";
        }
        if (mijozlarTarixi.empty()) cout << "Mijozlar tarixi hozircha bo'sh.\n";
    } else if (t == 2) {
        for (const auto& p : tolovlarTarixi) {
            cout << "#" << p.chekId << " | " << p.sana << " | Xona " << p.raqam << " | "
                 << p.mehmon << " | " << p.tolovTuri << " | +" << p.summa << " so'm\n";
        }
        if (tolovlarTarixi.empty()) cout << "To'lovlar tarixi hozircha bo'sh.\n";
    }
}

// 8. Daromad grafiklari (Haftalik / Oylik / Yillik — Admin)
void daromadGrafik() {
    cout << "\n [1] Haftalik   [2] Oylik   [3] Yillik : ";
    int d; cin >> d;
    long long baza = (d == 2) ? BAZA_OYLIK : (d == 3) ? BAZA_YILLIK : BAZA_HAFTALIK;
    long long jami = kassaNaqd + kassaKarta + kassaOnlayn + kassaBank;
    double foiz = ((double)(jami - baza) / baza) * 100.0;

    cout << "\nBaza: " << baza << " so'm | Joriy: " << jami << " so'm ("
         << (foiz >= 0 ? "+" : "") << fixed << setprecision(1) << foiz << "%)\n";
    long long maks = max(baza, jami); if (maks == 0) maks = 1;
    cout << "Baza : " << R_CYAN; for (int i = 0; i < (int)((double)baza / maks * 35); i++) cout << "#"; cout << R_RESET << "\n";
    cout << "Joriy: " << R_GREEN; for (int i = 0; i < (int)((double)jami / maks * 35); i++) cout << "#"; cout << R_RESET << "\n";
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    srand((unsigned)time(0));

    vector<Xona> xonalar(15);
    for (int i = 0; i < 15; i++) {
        xonalar[i].raqam = 101 + i;
        xonalar[i].toifa = (xonalar[i].raqam <= 108) ? "Ekonom" : "Lyuks";
        xonalar[i].narx  = (xonalar[i].raqam <= 108) ? 200000 : 450000;
        xonalar[i].mehmon = ""; xonalar[i].kun = 0; xonalar[i].umumiyHisob = 0; xonalar[i].tolanganSum = 0; xonalar[i].bepulIshlatildi = 0;
    }
    fayldanYuklash(xonalar);

    while (true) {
        if (!kirishEkrani()) break;
        while (true) {
            bannerChiz();
            cout << " [1] Xonalar ro'yxati\n";
            cout << " [2] Xona band qilish\n";
            cout << " [3] Muddatni uzaytirish yoki kamaytirish (+ / - kun)\n";
            cout << " [4] To'lov bo'limi (Naqd / Karta / Payme-Click / Bank STIR)\n";
            cout << " [5] Restoran menyusi (32 ta Milliy va Yevropa taomlari)\n";
            if (joriyRol == "ADMIN") {
                cout << " [6] Xonani bo'shatish va Arxivga yopish\n";
                cout << " [7] Mijozlar tarixi va To'lovlar jurnali\n";
                cout << " [8] Daromad hisoboti (Haftalik / Oylik / Yillik grafik)\n";
            }
            cout << " [9] Tungi / Kunduzgi rejim\n";
            cout << " [0] Profildan chiqish (Rolni almashtirish)\n";
            cout << "-----------------------------------------------------------------------------------------\n";
            cout << "Tanlovingiz: ";
            int t;
            if (!(cin >> t)) { if (cin.eof()) return 0; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (t == 0) break;
            else if (t == 1) xonalarRoyxati(xonalar);
            else if (t == 2) xonaBandQilish(xonalar);
            else if (t == 3) muddatOzgartirish(xonalar);
            else if (t == 4) tolovBolimi(xonalar);
            else if (t == 5) oshxonaBolimi(xonalar);
            else if (t == 6 && joriyRol == "ADMIN") xonaBoshatish(xonalar);
            else if (t == 7 && joriyRol == "ADMIN") tarixlarBolimi();
            else if (t == 8 && joriyRol == "ADMIN") daromadGrafik();
            else if (t == 9) rejimAlmashtir();
            else cout << R_RED << "Ruxsat yo'q yoki noto'g'ri tanlov!\n" << R_RESET;
        }
    }
    return 0;
}
