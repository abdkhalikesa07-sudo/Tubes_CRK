#ifndef CRK_H_INCLUDED
#define CRK_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// ADT
struct infoToppings {
    string nama_Topping;
    string tipe;
    int PowerBonus;
};

typedef struct elmToppings *adrTopping;

struct elmToppings {
    infoToppings info;
    adrTopping next;
};

struct infoCookie {
    string id_cookie;
    string name;
    string rarity;
    string role;
    int basePower;
};

typedef struct elmCookies *adrCookie;

struct elmCookies {
    infoCookie info;
    adrTopping firstT;
    adrCookie next;
};

struct indexChar {
    adrCookie first;
};

// Bond start
typedef struct elmBondMember *adrBondM;

struct elmBondMember {
    string id_cookie;
    adrBondM next;
};

struct infoBond {
    string id_Bond;
    string Bond_name;
    int BonusPower;
};

typedef struct elmBond *adrBond;

struct elmBond {
    infoBond info;
    adrBondM firstM;
    adrBond next;
};

struct ListBond {
    adrBond first;
};
// Bond end

// formation start
struct infoSlotteam {
    int nomor_slot;
    string line_position;
};

typedef struct elmSlotteam *adrST;

struct elmSlotteam {
    infoSlotteam info;
    adrCookie data_cookie;
    adrST prev;
    adrST next;
};

struct teamformation {
    adrST first;
    adrST last;
    int total_member; // total 5 member per team
};
// formation end

void initIndexChar(indexChar &IC);
void initListBond(ListBond &LB);
void initTeamFormation(teamformation &TF);

adrCookie cookieAlocation(string id, string name, string rarity, string role, int Base_Power);
adrTopping toppingAlocation(string name, string tipe_set, int Bonus_Power);
adrBond BondAlocation(string id_bond, string bond_name, int Bonus_Power);
adrBondM BondMemberAlocation(string id_cookie);
adrST STalocation(adrCookie cookie, string position);

void insertCookies(indexChar &IC, adrCookie neww);
adrCookie findCookie(indexChar IC, string id_cookie);
bool deleteCookie(indexChar &IC, teamformation &TF, string id_cookie);
void showALLIC(indexChar IC, ListBond LB);

adrTopping toppingAlocation(string name, string tipe_set, int Bonus_Power);
int countToppings(adrCookie cookie);
bool equipTopping(indexChar &IC, string id_cookie, adrTopping new_topping);
bool unequipTopping(indexChar &IC, string id_cookie, string Topping_name);
adrTopping findToppings(adrCookie cookie, string Topping_name);
void eraseALLtopping(adrCookie cookie);

void insertBond(ListBond &LB, adrBond neww);
adrBond findBond(ListBond LB, string id_bond);
bool addBondMember(ListBond &LB, string id_bond, string id_cookie);
bool isBondActive(indexChar IC, adrBond bond);
int hitungTotalBonusBond(indexChar IC, ListBond LB);
void showALLbond(indexChar IC, ListBond LB);

int hitungBonusToppings(adrCookie cookie);
int hitungBonusSet(adrCookie cookie);
int hitungTotalPowercookie(indexChar IC, ListBond LB, adrCookie cookie);
void showCookieDetail(indexChar IC, ListBond LB, adrCookie cookie);
void showCookieRank(indexChar IC, ListBond LB);

bool isCinTeam(teamformation TF, string id_cookie);
bool Addtoteam(teamformation &TF, indexChar iC, string id_cookie, string line_position);
bool delfromteam(teamformation &TF, string id_cookie);
void updateNoSlot(teamformation &TF);
int hitungTotalPowerTeam(indexChar IC, ListBond LB, teamformation TF);
void showTeamFormation(indexChar IC, ListBond LB, teamformation TF);
bool swapTeamPosition(teamformation &TF, int slot_one, int slot_two);

#endif // CRK_H_INCLUDED
