#include "crk.h"

// INISIALISASI

void initIndexChar(indexChar &IC) {
    IC.first = nullptr;
}

void initListBond(ListBond &LB) {
    LB.first = nullptr;
}

void initTeamFormation(teamformation &TF) {
    TF.first = nullptr;
    TF.last = nullptr;
    TF.total_member = 0;
}

// PENGELOLAAN PARENT LIST: INDEX CHAR (COOKIES)

// [createParent] Mengalokasikan elemen Parent (Cookie) baru ke memori
adrCookie cookieAlocation(string id, string name, string rarity, string role, int Base_Power) {
    adrCookie neww = new elmCookies;
    neww->info.id_cookie = id;
    neww->info.name = name;
    neww->info.rarity = rarity;
    neww->info.role = role;
    neww->info.basePower = Base_Power;
    neww->firstT = nullptr;
    neww->next = nullptr;
    return neww;
}

// [insertParent] Menambahkan elemen Parent (Cookie) baru ke akhir Parent List (insertLast)
void insertCookies(indexChar &IC, adrCookie neww) {
    if (findCookie(IC, neww->info.id_cookie) != nullptr) {
        cout << "[Gagal] ID Cookie " << neww->info.id_cookie << " sudah terdaftar di Index!\n";
        delete neww;
        return;
    }

    if (IC.first == nullptr) {
        IC.first = neww;
    } else {
        adrCookie temp = IC.first;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = neww;
    }
}

// [findParent] Mencari elemen Parent (Cookie) berdasarkan kunci id_cookie
adrCookie findCookie(indexChar IC, string id_cookie) {
    adrCookie temp = IC.first;
    while (temp != nullptr) {
        if (temp->info.id_cookie == id_cookie) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

// [deleteParent] Menghapus elemen Parent tertentu beserta seluruh Child Topping-nya (Cascade Delete)
bool deleteCookie(indexChar &IC, teamformation &TF, string id_cookie) {
    if (IC.first == nullptr) return false;

    adrCookie target = IC.first;
    adrCookie prev = nullptr;

    while (target != nullptr && target->info.id_cookie != id_cookie) {
        prev = target;
        target = target->next;
    }

    if (target == nullptr) return false;

    // 1. Keluarkan dari formasi tim terlebih dahulu agar tidak terjadi dangling pointer
    delfromteam(TF, id_cookie);

    // 2. Hapus seluruh elemen Child (Toppings) yang terhubung pada Parent ini
    eraseALLtopping(target);

    // 3. Lepas elemen Parent dari Parent List (menangani elemen pertama, tengah, maupun terakhir)
    if (prev == nullptr) {
        IC.first = target->next;
    } else {
        prev->next = target->next;
    }

    delete target;
    return true;
}

// [printAll & printParent] Menampilkan seluruh data Parent beserta daftar Child yang dimilikinya
void showALLIC(indexChar IC, ListBond LB) {
    cout << "\n==================== INDEX CHARACTER (MLL) ====================\n";
    if (IC.first == nullptr) {
        cout << "Index Char masih kosong.\n";
        return;
    }

    adrCookie curr = IC.first;
    while (curr != nullptr) {
        cout << "[" << curr->info.id_cookie << "] " << curr->info.name
             << " (" << curr->info.rarity << " - " << curr->info.role << ")\n";
        cout << "   Base Power  : " << curr->info.basePower
             << " | Total Power: " << hitungTotalPowercookie(IC, LB, curr) << "\n";
        cout << "   Toppings (" << countToppings(curr) << "/5): ";

        // Traversal Child List milik Parent curr
        adrTopping top = curr->firstT;
        if (top == nullptr) {
            cout << "Belum ada topping";
        } else {
            while (top != nullptr) {
                cout << top->info.nama_Topping << " [+" << top->info.PowerBonus << "]";
                if (top->next != nullptr) cout << " -> ";
                top = top->next;
            }
        }
        cout << "\n---------------------------------------------------------------\n";
        curr = curr->next;
    }
}

// PENGELOLAAN CHILD LIST: TOPPINGS

// [createChild] Mengalokasikan elemen Child (Topping) baru di memori
adrTopping toppingAlocation(string name, string tipe_set, int Bonus_Power) {
    adrTopping neww = new elmToppings;
    neww->info.nama_Topping = name;
    neww->info.tipe = tipe_set;
    neww->info.PowerBonus = Bonus_Power;
    neww->next = nullptr;
    return neww;
}

// Menghitung jumlah elemen Child (Topping) yang terpasang pada satu Parent (Cookie)
int countToppings(adrCookie cookie) {
    if (cookie == nullptr) return 0;
    int count = 0;
    adrTopping temp = cookie->firstT;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

// [insertChild] Menambahkan elemen Child (Topping) baru ke dalam Child List milik Parent tertentu
bool equipTopping(indexChar &IC, string id_cookie, adrTopping new_topping) {
    adrCookie target = findCookie(IC, id_cookie);
    if (target == nullptr) {
        cout << "[Gagal] Cookie tidak ditemukan.\n";
        delete new_topping;
        return false;
    }

    if (countToppings(target) >= 5) {
        cout << "[Gagal] Slot topping " << target->info.name << " sudah penuh (Maks 5)!\n";
        delete new_topping;
        return false;
    }

    if (target->firstT == nullptr) {
        target->firstT = new_topping;
    } else {
        adrTopping temp = target->firstT;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = new_topping;
    }
    return true;
}

// [deleteChild] Menghapus elemen Child (Topping) tertentu dari Child List milik Parent tertentu
bool unequipTopping(indexChar &IC, string id_cookie, string Topping_name) {
    adrCookie target = findCookie(IC, id_cookie);
    if (target == nullptr || target->firstT == nullptr) return false;

    adrTopping curr = target->firstT;
    adrTopping prev = nullptr;

    while (curr != nullptr && curr->info.nama_Topping != Topping_name) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) return false;

    // Lepas node Child tanpa memengaruhi Parent lain
    if (prev == nullptr) {
        target->firstT = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    return true;
}

// [findChild] Mencari elemen Child (Topping) berdasarkan nama_Topping pada Parent tertentu
adrTopping findToppings(adrCookie cookie, string Topping_name) {
    if (cookie == nullptr) return nullptr;

    adrTopping curr = cookie->firstT;
    while (curr != nullptr) {
        if (curr->info.nama_Topping == Topping_name) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// Menghapus seluruh elemen Child (Topping) milik satu Parent (dipanggil saat deleteCookie)
void eraseALLtopping(adrCookie cookie) {
    if (cookie == nullptr) return;
    adrTopping curr = cookie->firstT;
    while (curr != nullptr) {
        adrTopping hapus = curr;
        curr = curr->next;
        delete hapus;
    }
    cookie->firstT = nullptr;
}

// PENGELOLAAN SISTEM COOKIE BOND (MLL)

adrBond BondAlocation(string id_bond, string bond_name, int Bonus_Power) {
    adrBond neww = new elmBond;
    neww->info.id_Bond = id_bond;
    neww->info.Bond_name = bond_name;
    neww->info.BonusPower = Bonus_Power;
    neww->firstM = nullptr;
    neww->next = nullptr;
    return neww;
}

adrBondM BondMemberAlocation(string id_cookie) {
    adrBondM neww = new elmBondMember;
    neww->id_cookie = id_cookie;
    neww->next = nullptr;
    return neww;
}

void insertBond(ListBond &LB, adrBond neww) {
    if (findBond(LB, neww->info.id_Bond) != nullptr) {
        cout << "[Gagal] ID Bond " << neww->info.id_Bond << " sudah ada!\n";
        delete neww;
        return;
    }

    if (LB.first == nullptr) {
        LB.first = neww;
    } else {
        adrBond temp = LB.first;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = neww;
    }
}

adrBond findBond(ListBond LB, string id_bond) {
    adrBond temp = LB.first;
    while (temp != nullptr) {
        if (temp->info.id_Bond == id_bond) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

bool addBondMember(ListBond &LB, string id_bond, string id_cookie) {
    adrBond target = findBond(LB, id_bond);
    if (target == nullptr) return false;

    adrBondM cek = target->firstM;
    while (cek != nullptr) {
        if (cek->id_cookie == id_cookie) return false;
        cek = cek->next;
    }

    adrBondM neww = BondMemberAlocation(id_cookie);
    if (target->firstM == nullptr) {
        target->firstM = neww;
    } else {
        adrBondM temp = target->firstM;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = neww;
    }
    return true;
}

bool isBondActive(indexChar IC, adrBond bond) {
    if (bond == nullptr || bond->firstM == nullptr) return false;

    adrBondM member = bond->firstM;
    while (member != nullptr) {
        if (findCookie(IC, member->id_cookie) == nullptr) {
            return false;
        }
        member = member->next;
    }
    return true;
}

int hitungTotalBonusBond(indexChar IC, ListBond LB) {
    int total_buff = 0;
    adrBond curr = LB.first;
    while (curr != nullptr) {
        if (isBondActive(IC, curr)) {
            total_buff += curr->info.BonusPower;
        }
        curr = curr->next;
    }
    return total_buff;
}

void showALLbond(indexChar IC, ListBond LB) {
    cout << "\n==================== COOKIE BONDS (MLL) ====================\n";
    if (LB.first == nullptr) {
        cout << "Belum ada data Cookie Bond.\n";
        return;
    }

    adrBond curr = LB.first;
    while (curr != nullptr) {
        bool aktif = isBondActive(IC, curr);
        cout << "[" << curr->info.id_Bond << "] " << curr->info.Bond_name
             << " | Buff Power: +" << curr->info.BonusPower
             << " | Status: " << (aktif ? "[AKTIF]" : "[BELUM LENGKAP]") << "\n";
        cout << "   Syarat Cookie: ";

        adrBondM mem = curr->firstM;
        if (mem == nullptr) {
            cout << "Belum ada anggota";
        } else {
            while (mem != nullptr) {
                adrCookie c = findCookie(IC, mem->id_cookie);
                if (c != nullptr) {
                    cout << mem->id_cookie << " (" << c->info.name << " - Dimiliki)";
                } else {
                    cout << mem->id_cookie << " (Belum Dimiliki)";
                }
                if (mem->next != nullptr) cout << ", ";
                mem = mem->next;
            }
        }
        cout << "\n------------------------------------------------------------\n";
        curr = curr->next;
    }
    cout << "Total Global Bond Buff Aktif: +" << hitungTotalBonusBond(IC, LB) << " Power\n";
}

// KALKULASI TOTAL POWER, SET BONUS & RANKING

int hitungBonusToppings(adrCookie cookie) {
    if (cookie == nullptr) return 0;
    int total = 0;
    adrTopping temp = cookie->firstT;
    while (temp != nullptr) {
        total += temp->info.PowerBonus;
        temp = temp->next;
    }
    return total;
}

int hitungBonusSet(adrCookie cookie) {
    if (cookie == nullptr) return 0;

    int countATK = 0, countCD = 0, countDMG = 0;
    adrTopping temp = cookie->firstT;
    while (temp != nullptr) {
        if (temp->info.tipe == "ATK") countATK++;
        else if (temp->info.tipe == "CD") countCD++;
        else if (temp->info.tipe == "DMG_RES") countDMG++;
        temp = temp->next;
    }

    int max_sama = countATK;
    if (countCD > max_sama) max_sama = countCD;
    if (countDMG > max_sama) max_sama = countDMG;

    if (max_sama == 5) {
        return (cookie->info.basePower * 15) / 100;
    } else if (max_sama >= 3) {
        return (cookie->info.basePower * 5) / 100;
    }
    return 0;
}

int hitungTotalPowercookie(indexChar IC, ListBond LB, adrCookie cookie) {
    if (cookie == nullptr) return 0;
    return cookie->info.basePower
         + hitungBonusToppings(cookie)
         + hitungBonusSet(cookie)
         + hitungTotalBonusBond(IC, LB);
}

void showCookieDetail(indexChar IC, ListBond LB, adrCookie cookie) {
    if (cookie == nullptr) {
        cout << "Cookie tidak ditemukan.\n";
        return;
    }
    int bonus_top = hitungBonusToppings(cookie);
    int bonus_set = hitungBonusSet(cookie);
    int bonus_bond = hitungTotalBonusBond(IC, LB);
    int total = hitungTotalPowercookie(IC, LB, cookie);

    cout << "\n--- RINCIAN POWER: " << cookie->info.name << " ---\n";
    cout << "Base Power       : " << cookie->info.basePower << "\n";
    cout << "Bonus Toppings   : +" << bonus_top << " (" << countToppings(cookie) << " terpasang)\n";
    cout << "Topping Set Buff : +" << bonus_set << "\n";
    cout << "Cookie Bond Buff : +" << bonus_bond << "\n";
    cout << "------------------------------------------\n";
    cout << "TOTAL POWER      : " << total << "\n";
}

void showCookieRank(indexChar IC, ListBond LB) {
    if (IC.first == nullptr) {
        cout << "Index Char kosong.\n";
        return;
    }

    int n = 0;
    adrCookie temp = IC.first;
    while (temp != nullptr) {
        n++;
        temp = temp->next;
    }

    adrCookie* arr = new adrCookie[n];
    temp = IC.first;
    for (int i = 0; i < n; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (hitungTotalPowercookie(IC, LB, arr[j]) < hitungTotalPowercookie(IC, LB, arr[j + 1])) {
                adrCookie swap = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = swap;
            }
        }
    }

    cout << "\n================ LEADERBOARD TOTAL POWER ================\n";
    for (int i = 0; i < n; i++) {
        cout << "#" << (i + 1) << " " << arr[i]->info.name
             << " [" << arr[i]->info.id_cookie << "] - Power: "
             << hitungTotalPowercookie(IC, LB, arr[i]) << "\n";
    }
    cout << "=========================================================\n";

    delete[] arr;
}

// PENGELOLAAN FORMASI TIM (DOUBLY LINKED LIST)

adrST STalocation(adrCookie cookie, string position) {
    adrST neww = new elmSlotteam;
    neww->info.nomor_slot = 0;
    neww->info.line_position = position;
    neww->data_cookie = cookie;
    neww->prev = nullptr;
    neww->next = nullptr;
    return neww;
}

bool isCinTeam(teamformation TF, string id_cookie) {
    adrST curr = TF.first;
    while (curr != nullptr) {
        if (curr->data_cookie->info.id_cookie == id_cookie) return true;
        curr = curr->next;
    }
    return false;
}

void updateNoSlot(teamformation &TF) {
    int idx = 1;
    adrST curr = TF.first;
    while (curr != nullptr) {
        curr->info.nomor_slot = idx++;
        curr = curr->next;
    }
}

bool Addtoteam(teamformation &TF, indexChar iC, string id_cookie, string line_position) {
    if (TF.total_member >= 5) {
        cout << "[Gagal] Formasi tim sudah penuh (Maksimal 5 Cookie)!\n";
        return false;
    }
    if (isCinTeam(TF, id_cookie)) {
        cout << "[Gagal] Cookie sudah berada di dalam tim!\n";
        return false;
    }

    adrCookie cookie = findCookie(iC, id_cookie);
    if (cookie == nullptr) {
        cout << "[Gagal] ID Cookie tidak ditemukan di Index Char!\n";
        return false;
    }

    adrST neww = STalocation(cookie, line_position);

    if (TF.first == nullptr) {
        TF.first = neww;
        TF.last = neww;
    } else if (line_position == "Front") {
        neww->next = TF.first;
        TF.first->prev = neww;
        TF.first = neww;
    } else if (line_position == "Rear") {
        neww->prev = TF.last;
        TF.last->next = neww;
        TF.last = neww;
    } else {
        adrST curr = TF.first;
        while (curr != nullptr && curr->info.line_position != "Rear") {
            curr = curr->next;
        }
        if (curr == nullptr) {
            neww->prev = TF.last;
            TF.last->next = neww;
            TF.last = neww;
        } else if (curr == TF.first) {
            neww->next = TF.first;
            TF.first->prev = neww;
            TF.first = neww;
        } else {
            neww->next = curr;
            neww->prev = curr->prev;
            curr->prev->next = neww;
            curr->prev = neww;
        }
    }

    TF.total_member++;
    updateNoSlot(TF);
    return true;
}

bool delfromteam(teamformation &TF, string id_cookie) {
    adrST curr = TF.first;
    while (curr != nullptr && curr->data_cookie->info.id_cookie != id_cookie) {
        curr = curr->next;
    }

    if (curr == nullptr) return false;

    if (curr == TF.first && curr == TF.last) {
        TF.first = nullptr;
        TF.last = nullptr;
    } else if (curr == TF.first) {
        TF.first = curr->next;
        TF.first->prev = nullptr;
    } else if (curr == TF.last) {
        TF.last = curr->prev;
        TF.last->next = nullptr;
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }

    delete curr;
    TF.total_member--;
    updateNoSlot(TF);
    return true;
}

int hitungTotalPowerTeam(indexChar IC, ListBond LB, teamformation TF) {
    int total = 0;
    adrST curr = TF.first;
    while (curr != nullptr) {
        total += hitungTotalPowercookie(IC, LB, curr->data_cookie);
        curr = curr->next;
    }
    return total;
}

void showTeamFormation(indexChar IC, ListBond LB, teamformation TF) {
    cout << "\n================ FORMASI TIM AKTIF (DLL) ================\n";
    cout << "Arah Musuh <--- [FRONT] ... [MIDDLE] ... [REAR]\n\n";

    if (TF.first == nullptr) {
        cout << "Belum ada Cookie dalam formasi tim.\n";
        return;
    }

    adrST curr = TF.first;
    while (curr != nullptr) {
        cout << "Slot " << curr->info.nomor_slot << " [" << curr->info.line_position << "] : "
             << curr->data_cookie->info.name << " (" << curr->data_cookie->info.id_cookie << ")"
             << " | Power: " << hitungTotalPowercookie(IC, LB, curr->data_cookie);
        if (curr->next != nullptr) cout << "\n   <==>\n";
        else cout << "\n";
        curr = curr->next;
    }
    cout << "\n---------------------------------------------------------\n";
    cout << "TOTAL TEAM POWER : " << hitungTotalPowerTeam(IC, LB, TF) << "\n";
    cout << "=========================================================\n";
}

bool swapTeamPosition(teamformation &TF, int slot_one, int slot_two) {
    if (slot_one == slot_two) return false;

    adrST nodeA = TF.first;
    while (nodeA != nullptr && nodeA->info.nomor_slot != slot_one) nodeA = nodeA->next;

    adrST nodeB = TF.first;
    while (nodeB != nullptr && nodeB->info.nomor_slot != slot_two) nodeB = nodeB->next;

    if (nodeA == nullptr || nodeB == nullptr) return false;

    adrCookie tempCookie = nodeA->data_cookie;
    string tempLine = nodeA->info.line_position;

    nodeA->data_cookie = nodeB->data_cookie;
    nodeA->info.line_position = nodeB->info.line_position;

    nodeB->data_cookie = tempCookie;
    nodeB->info.line_position = tempLine;

    return true;
}
