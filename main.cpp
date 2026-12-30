#include "crk.h"

void seedInitialData(indexChar &IC, ListBond &LB, teamformation &TF) {
    // 1. Seed Index Character (Parent List - 4 Parent)
    insertCookies(IC, cookieAlocation("CK01", "Hollyberry Cookie", "Ancient", "Defense", 45000));
    insertCookies(IC, cookieAlocation("CK02", "Wind Archer Cookie", "Legendary", "Ranged", 58000));
    insertCookies(IC, cookieAlocation("CK03", "Pure Vanilla Cookie", "Ancient", "Healing", 41000));
    insertCookies(IC, cookieAlocation("CK04", "Dark Cacao Cookie", "Ancient", "Charge", 52000));

    // 2. Seed Toppings (Child List - 5 Child)
    equipTopping(IC, "CK02", toppingAlocation("Searing Raspberry M", "ATK", 3200));
    equipTopping(IC, "CK02", toppingAlocation("Searing Raspberry M", "ATK", 3100));
    equipTopping(IC, "CK02", toppingAlocation("Searing Raspberry M", "ATK", 3300));

    equipTopping(IC, "CK01", toppingAlocation("Solid Almond M", "DMG_RES", 2800));
    equipTopping(IC, "CK01", toppingAlocation("Solid Almond M", "DMG_RES", 2900));

    // 3. Seed Cookie Bonds
    insertBond(LB, BondAlocation("BND01", "Ancient Heroes", 4500));
    addBondMember(LB, "BND01", "CK01");
    addBondMember(LB, "BND01", "CK03");
    addBondMember(LB, "BND01", "CK04");

    insertBond(LB, BondAlocation("BND02", "Legendary Wind & Fire", 6000));
    addBondMember(LB, "BND02", "CK02");
    addBondMember(LB, "BND02", "CK05");

    // 4. Seed Formasi Tim
    Addtoteam(TF, IC, "CK01", "Front");
    Addtoteam(TF, IC, "CK02", "Middle");
    Addtoteam(TF, IC, "CK03", "Rear");
}

int main() {
    indexChar IC;
    ListBond LB;
    teamformation TF;

    initIndexChar(IC);
    initListBond(LB);
    initTeamFormation(TF);
    seedInitialData(IC, LB, TF);

    int pilihan;
    do {
        cout << "\n======================================================\n";
        cout << "   COOKIE RUN: KINGDOM - TEAM, BOND & INDEX MANAGER   \n";
        cout << "======================================================\n";
        cout << "1.  Lihat Semua Index Character (MLL)\n";
        cout << "2.  Tambah Cookie Baru ke Index Char\n";
        cout << "3.  Pasang Topping ke Cookie (Max 5)\n";
        cout << "4.  Lepas Topping dari Cookie\n";
        cout << "5.  Cek Rincian Total Power Cookie\n";
        cout << "6.  Lihat Leaderboard Ranking Power\n";
        cout << "7.  Hapus Cookie dari Index (Cascade Delete)\n";
        cout << "------------------------------------------------------\n";
        cout << "8.  Lihat Daftar Cookie Bonds & Status Aktif (MLL)\n";
        cout << "9.  Buat Cookie Bond Baru\n";
        cout << "10. Tambah Syarat Cookie ke dalam Bond\n";
        cout << "------------------------------------------------------\n";
        cout << "11. Lihat Formasi Tim Aktif (DLL)\n";
        cout << "12. Tambah Cookie ke Formasi Tim\n";
        cout << "13. Tukar Posisi Slot Tim (Swap)\n";
        cout << "14. Hapus Cookie dari Formasi Tim\n";
        cout << "15. Cari Topping pada Cookie (findToppings)\n";
        cout << "0.  Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            showALLIC(IC, LB);

        } else if (pilihan == 2) {
            string id, nama, rarity, role;
            int base_power;
            cout << "ID Cookie (misal CK05) : "; getline(cin, id);
            cout << "Nama Cookie            : "; getline(cin, nama);
            cout << "Rarity                 : "; getline(cin, rarity);
            cout << "Role                   : "; getline(cin, role);
            cout << "Base Power             : "; cin >> base_power;
            insertCookies(IC, cookieAlocation(id, nama, rarity, role, base_power));
            cout << "[Sukses] Cookie berhasil ditambahkan ke Index.\n";

        } else if (pilihan == 3) {
            string id, nama_top, tipe_set;
            int bonus;
            cout << "ID Cookie tujuan                      : "; getline(cin, id);
            cout << "Nama Topping                          : "; getline(cin, nama_top);
            cout << "Tipe Set (ATK / CD / DMG_RES)         : "; getline(cin, tipe_set);
            cout << "Bonus Power                           : "; cin >> bonus;
            if (equipTopping(IC, id, toppingAlocation(nama_top, tipe_set, bonus))) {
                cout << "[Sukses] Topping berhasil dipasang!\n";
            }

        } else if (pilihan == 4) {
            string id, nama_top;
            cout << "ID Cookie        : "; getline(cin, id);
            cout << "Nama Topping     : "; getline(cin, nama_top);
            if (unequipTopping(IC, id, nama_top)) {
                cout << "[Sukses] Topping berhasil dilepas.\n";
            } else {
                cout << "[Gagal] Cookie atau topping tidak ditemukan.\n";
            }

        } else if (pilihan == 5) {
            string id;
            cout << "Masukkan ID Cookie: "; getline(cin, id);
            showCookieDetail(IC, LB, findCookie(IC, id));

        } else if (pilihan == 6) {
            showCookieRank(IC, LB);

        } else if (pilihan == 7) {
            string id;
            cout << "ID Cookie yang akan dihapus: "; getline(cin, id);
            if (deleteCookie(IC, TF, id)) {
                cout << "[Sukses] Cookie beserta seluruh topping-nya dihapus.\n";
            } else {
                cout << "[Gagal] ID Cookie tidak ditemukan.\n";
            }

        } else if (pilihan == 8) {
            showALLbond(IC, LB);

        } else if (pilihan == 9) {
            string id_bond, nama_bond;
            int buff;
            cout << "ID Bond (misal BND03) : "; getline(cin, id_bond);
            cout << "Nama Bond             : "; getline(cin, nama_bond);
            cout << "Bonus Global Power    : "; cin >> buff;
            insertBond(LB, BondAlocation(id_bond, nama_bond, buff));
            cout << "[Sukses] Bond baru berhasil dibuat.\n";

        } else if (pilihan == 10) {
            string id_bond, id_cookie;
            cout << "ID Bond tujuan        : "; getline(cin, id_bond);
            cout << "ID Cookie anggota     : "; getline(cin, id_cookie);
            if (addBondMember(LB, id_bond, id_cookie)) {
                cout << "[Sukses] Anggota Bond berhasil ditambahkan.\n";
            } else {
                cout << "[Gagal] Bond tidak ditemukan atau Cookie sudah terdaftar di Bond ini.\n";
            }

        } else if (pilihan == 11) {
            showTeamFormation(IC, LB, TF);

        } else if (pilihan == 12) {
            string id, line;
            cout << "ID Cookie yang dimasukkan ke tim : "; getline(cin, id);
            cout << "Posisi Line (Front/Middle/Rear)  : "; getline(cin, line);
            if (Addtoteam(TF, IC, id, line)) {
                cout << "[Sukses] Cookie masuk ke formasi tim!\n";
            }

        } else if (pilihan == 13) {
            int slotA, slotB;
            showTeamFormation(IC, LB, TF);
            cout << "Nomor Slot pertama : "; cin >> slotA;
            cout << "Nomor Slot kedua   : "; cin >> slotB;
            if (swapTeamPosition(TF, slotA, slotB)) {
                cout << "[Sukses] Posisi slot berhasil ditukar!\n";
                showTeamFormation(IC, LB, TF);
            } else {
                cout << "[Gagal] Nomor slot tidak valid.\n";
            }

        } else if (pilihan == 14) {
            string id;
            showTeamFormation(IC, LB, TF);
            cout << "ID Cookie yang dikeluarkan dari tim: "; getline(cin, id);
            if (delfromteam(TF, id)) {
                cout << "[Sukses] Cookie berhasil dikeluarkan dari tim.\n";
            } else {
                cout << "[Gagal] Cookie tidak ada di dalam tim.\n";
            }

        } else if (pilihan == 15) {
            string id, nama_top;
            cout << "ID Cookie yang dicari topping-nya : "; getline(cin, id);
            adrCookie c = findCookie(IC, id);
            if (c == nullptr) {
                cout << "[Gagal] Cookie dengan ID " << id << " tidak ditemukan.\n";
            } else {
                cout << "Nama Topping yang dicari          : "; getline(cin, nama_top);
                adrTopping t = findToppings(c, nama_top);
                if (t != nullptr) {
                    cout << "[Ditemukan] " << t->info.nama_Topping
                         << " | Tipe Set: " << t->info.tipe
                         << " | Bonus Power: +" << t->info.PowerBonus
                         << " (Terpasang pada " << c->info.name << ")\n";
                } else {
                    cout << "[Tidak Ditemukan] Topping \"" << nama_top
                         << "\" tidak terpasang pada " << c->info.name << ".\n";
                }
            }
        }
    } while (pilihan != 0);

    return 0;
}
