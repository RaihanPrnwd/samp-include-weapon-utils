/*
    ============================================================
    INCLUDE: Weapon System Utility (weapon_utils.inc)
    ------------------------------------------------------------
    Author   : Raihan Purnawadi
    Github   : https://github.com/RaihanPrnwd
    Deskripsi: Kumpulan fungsi & macro untuk mempermudah pembuatan sistem senjata di SA-MP pawn.
    Plug n Play, tinggal #include <weapon_utils> di script kamu!
    Description: A collection of functions & macros to simplify weapon system creation in SA-MP pawn.
    Plug n Play, just #include <weapon_utils> in your script!
    ============================================================
*/

/*
[ID]
Include ini menyediakan berbagai function siap pakai dan macro praktis untuk scripting senjata,
mulai dari memberi/ambil senjata ke player, cek peluru, pengaturan slot, save/load, anti cheat,
list weapon, grant packs, logik utilitas senjata (banned, allowed, level req, restrict), dan lainnya!

[EN]
This include provides ready-to-use functions & handy macros for weapon scripting:
giving/removing weapons, ammo checking, manipulation, slots, save/load, anti cheat,
weapon list, gun packs, ban/restrict logic, and much more.

# Cara penggunaan:
    - Cukup tambahkan #include <weapon_utils> pada GM, filterscript, atau mode Anda!
    - Semua fungsi siap pakai, tanpa perlu konfigurasi tambahan.
    - Support custom rules (misal allowed list, banned list).

# Usage:
    - Simply add #include <weapon_utils> in your GM, filterscript, or mode!
    - All functions are ready to use, no extra config needed.
    - Supports custom rules (e.g., allowed list, banned list).
*/

// ---------------------------------------------
// KONFIGURASI DASAR (UBAH JIKA PERLU)
// BASIC CONFIGURATION (EDIT IF NEEDED)
// ---------------------------------------------
#include <a_samp>
#if !defined MAX_PLAYERS
    #define MAX_PLAYERS 1000
#endif

// ---------------------------------------------
// MACRO/MINOR DEFINE
// ---------------------------------------------

#define MAX_WEAPON_SLOTS   (13)
#define MAX_WEAPON_ID      (46)

// Dapatkan nama senjata pendek (tanpa GetWeaponName)
// Get short weapon name (without GetWeaponName)
#define WEAPONNAME_SHORT(%1)    WeaponShortName(%1)

// ---------------------------------------------
// FUNGSI DASAR WEAPON GIVING/REMOVING
// BASIC WEAPON GIVING/REMOVING FUNCTIONS
// ---------------------------------------------

/* Beri senjata ke player dengan jumlah peluru spesifik */
/* Give weapon to player with specific ammo amount */
stock GiveWeapon(playerid, weaponid, ammo)
{
    if(IsPlayerConnected(playerid))
        GivePlayerWeapon(playerid, weaponid, ammo);
}

/* Hapus/ambil senjata tertentu dari player */
/* Remove/take specific weapon from player */
stock RemoveWeapon(playerid, weaponid)
{
    if(IsPlayerConnected(playerid))
        ResetPlayerWeaponSlot(playerid, weaponid);
}

/* Hapus semua senjata dari player */
/* Remove all weapons from a player */
stock RemoveAllWeapons(playerid)
{
    if(IsPlayerConnected(playerid))
        ResetPlayerWeapons(playerid); // SA-MP native
}

/* Reset/Hapus slot senjata tertentu */
/* Reset/Remove specific weapon slot */
stock ResetPlayerWeaponSlot(playerid, weaponid)
{
    if(!IsPlayerConnected(playerid)) return;
    for(new s = 0; s < MAX_WEAPON_SLOTS; s++)
    {
        if(GetPlayerWeaponInSlot(playerid, s) == weaponid)
        {
            RemovePlayerWeapon(playerid, weaponid);
            break;
        }
    }
}

// ---------------------------------------------
// UTILITY: AMMO-RELATED
// ---------------------------------------------

/* Cek apakah player memiliki senjata tertentu di slot manapun */
/* Check if player has a specific weapon in any slot */
stock HasWeapon(playerid, weaponid)
{
    if(!IsPlayerConnected(playerid)) return 0;
    for(new s = 0; s < MAX_WEAPON_SLOTS; s++)
    {
        new w = GetPlayerWeaponInSlot(playerid, s);
        if(w == weaponid) return 1;
    }
    return 0;
}

/* Ambil jumlah peluru dari weapon id */
/* Get ammo amount of weapon id */
stock GetWeaponAmmo(playerid, weaponid)
{
    if(!IsPlayerConnected(playerid)) return 0;
    for(new s = 0; s < MAX_WEAPON_SLOTS; s++)
    {
        if(GetPlayerWeaponInSlot(playerid, s) == weaponid)
            return GetPlayerAmmoInSlot(playerid, s);
    }
    return 0;
}

/* Ambil total jumlah peluru dari semua senjata player */
/* Get total ammo count from all player's weapons */
stock GetTotalAmmo(playerid)
{
    new total = 0;
    if(!IsPlayerConnected(playerid)) return total;
    for(new s = 0; s < MAX_WEAPON_SLOTS; s++)
    {
        total += GetPlayerAmmoInSlot(playerid, s);
    }
    return total;
}

/* Set ammo senjata spesifik player (replace, kloning, tanpa native) */
/* Set specific player's weapon ammo (replace, clone, non-native) */
stock SetWeaponAmmo(playerid, weaponid, ammo)
{
    if(!IsPlayerConnected(playerid)) return;
    RemoveWeapon(playerid, weaponid);
    GiveWeapon(playerid, weaponid, ammo);
}

// ---------------------------------------------
// UTILITY: WEAPON SWITCH & SLOT CHECK
// ---------------------------------------------

/* Dapatkan weapon id dari slot tertentu (0 jika kosong) */
/* Get weapon id from specific slot (0 if empty) */
stock GetWeaponInSlot(playerid, slot)
{
    if(IsPlayerConnected(playerid) && slot >= 0 && slot < MAX_WEAPON_SLOTS)
        return GetPlayerWeaponInSlot(playerid, slot);
    return 0;
}

/* Set player ke slot/senjata tertentu tanpa anim bug */
/* Set player to specific slot/weapon without anim bug */
stock SwitchWeaponSlot(playerid, slot)
{
    if(!IsPlayerConnected(playerid)) return 0;
    SetPlayerArmedWeapon(playerid, 0);
    SetPlayerArmedWeapon(playerid, GetPlayerWeaponInSlot(playerid, slot));
    return 1;
}

/* Ambil senjata yang sedang dipakai player saat ini */
/* Get the weapon currently used by player */
stock GetCurrentWeapon(playerid)
{
    if(IsPlayerConnected(playerid))
        return GetPlayerWeapon(playerid);
    return 0;
}

/* Ambil jumlah ammo senjata yang sedang dipakai */
/* Get ammo amount of currently used weapon */
stock GetCurrentWeaponAmmo(playerid)
{
    if(IsPlayerConnected(playerid))
        return GetPlayerAmmo(playerid);
    return 0;
}

// ---------------------------------------------
// GUNPACKS & FAST GRANT
// ---------------------------------------------

/* Grant senjata set hunting pack */
/* Give hunting weapons pack */
stock GiveHuntingPack(playerid)
{
    GiveWeapon(playerid, 25, 50);   // Shotgun
    GiveWeapon(playerid, 33, 20);   // Rifle
    GiveWeapon(playerid, 22, 90);   // Colt45
}

/* Grant senjata set police pack */
/* Give police weapons pack */
stock GivePolicePack(playerid)
{
    GiveWeapon(playerid, 3, 1);     // Bat
    GiveWeapon(playerid, 24, 100);  // Deagle
    GiveWeapon(playerid, 29, 180);  // MP5
    GiveWeapon(playerid, 31, 300);  // M4
    GiveWeapon(playerid, 41, 600);  // Spraycan
}

/* Gunpack all (superadmin!) */
/* Give all weapons (superadmin!) */
stock GiveFullWeaponPack(playerid)
{
    if(!IsPlayerConnected(playerid)) return;
    for(new i = 1; i <= MAX_WEAPON_ID; i++)
    {
        GiveWeapon(playerid, i, 999);
    }
}

// ---------------------------------------------
// UTILITY: WEAPON NAME, CATEGORY, ICON
// ---------------------------------------------

/* Dapatkan nama senjata dari weapon id */
/* Get weapon name from weapon id */
stock GetWeaponNameEx(weaponid, dest[], len)
{
    if(weaponid < 1 || weaponid > MAX_WEAPON_ID)
    {
        format(dest, len, "INVALID");
        return;
    }
    GetWeaponName(weaponid, dest, len);
    if(!strlen(dest)) format(dest, len, "Unknown");
}

/* Dapatkan nama pendek dari weapon id */
/* Get short name from weapon id */
stock WeaponShortName(weaponid)
{
    static const names[][10] = {
        "-", "BrassKnuck", "GolfClub", "NiteStick", "Knife", "Bat", "Shovel", "PoolCue", "Katana", "Chainsaw",
        "PurpleDildo", "Dildo2", "Vibrator", "SilverVibe", "Flowers", "Cane", "Grenade", "TearGas", "Molotov",
        "Colt45", "Silenced", "Deagle", "Shotgun", "Sawnoff", "CombatSG", "Uzi", "MP5", "AK47", "M4", "Tec9",
        "Rifle", "Heatseek", "Rocket", "Flamethrow", "Minigun", "Satchel", "Bomb", "Spraycan", "FireExt", "Camera",
        "NVG", "IRGoggles", "Parachute"
    };
    if(weaponid >= 1 && weaponid <= sizeof(names))
        return names[weaponid-1];
    return "-";
}

/* Dapatkan tipe/kategori weapon (melee, shotgun, smg, rifle, heavy, etc) */
/* Get type/category of weapon (melee, shotgun, smg, rifle, heavy, etc) */
stock GetWeaponCategory(weaponid, dest[], len)
{
    static const cat[][16] = {
        "None",     // 0
        "Melee",    // 1-15
        "Grenade",  // 16-18
        "Handgun",  // 22-24
        "Shotgun",  // 25-27
        "SMG",      // 28-32
        "Rifle",    // 33,34
        "Heavy",    // 35-38
        "Equipment" // 39-46
    };
    if(weaponid >= 1 && weaponid <= 15) format(dest, len, cat[1]);
    else if(weaponid >= 16 && weaponid <= 18) format(dest, len, cat[2]);
    else if(weaponid >= 22 && weaponid <= 24) format(dest, len, cat[3]);
    else if(weaponid >= 25 && weaponid <= 27) format(dest, len, cat[4]);
    else if(weaponid >= 28 && weaponid <= 32) format(dest, len, cat[5]);
    else if(weaponid >= 33 && weaponid <= 34) format(dest, len, cat[6]);
    else if(weaponid >= 35 && weaponid <= 38) format(dest, len, cat[7]);
    else if(weaponid >= 39 && weaponid <= 46) format(dest, len, cat[8]);
    else format(dest, len, cat[0]);
}

/* Dapatkan icon/kode/emoji dari weapon id */
/* Get icon/code/emoji from weapon id */
stock GetWeaponIcon(weaponid, dest[], len)
{
    // Gunakan emoji Weapon jika cocok
    // Use weapon emoji if exists
    static const icons[][6] = {
        "", "🥊", "🏌️", "👮", "🔪", "🏏", "⛏️", "🎱", "🗡️", "🪚",
        "🍆", "🍆", "🔌", "🔦", "🌹", "👒", "💣", "💥", "🔥",
        "🔫", "🔫", "🔫", "🔫", "🔫", "🔫", "🔫", "🔫", "🔫", "🔫", "🔫",
        "🔫", "⚡", "💣", "🔥", "🔫", "💣", "💣", "🖌️", "🔥", "📷",
        "🕶️", "🕶️", "🪂"
    };
    if(weaponid >= 1 && weaponid <= sizeof(icons))
        format(dest, len, "%s", icons[weaponid]);
    else format(dest, len, "");
}

// ---------------------------------------------
// WEAPON RESTRICTIONS/ALLOW/BAN SYSTEM
// ---------------------------------------------

// Gunakan array bool untuk menandai weapon apa yang dilarang/diizinkan
// Use bool array to mark which weapons are banned/allowed
new bool:g_WeaponBanned[MAX_WEAPON_ID+1];
// Removed g_WeaponAllowed because it's unused

/* Ban weapon tertentu dari diberikan ke player/command */
/* Ban specific weapon from being given to player/command */
stock BanWeapon(weaponid)
{
    if(weaponid >= 1 && weaponid <= MAX_WEAPON_ID)
        g_WeaponBanned[weaponid] = true;
}
/* Allow weapon tertentu (reset ban) */
/* Allow specific weapon (reset ban) */
stock AllowWeapon(weaponid)
{
    if(weaponid >= 1 && weaponid <= MAX_WEAPON_ID)
        g_WeaponBanned[weaponid] = false;
}
/* Allow/ban global (semua) */
/* Allow/ban all weapons globally */
stock AllowAllWeapons()
{
    for(new i = 1; i <= MAX_WEAPON_ID; i++) g_WeaponBanned[i] = false;
}
stock BanAllWeapons()
{
    for(new i = 1; i <= MAX_WEAPON_ID; i++) g_WeaponBanned[i] = true;
    g_WeaponBanned[0] = false; // keep fist allowed
}
/* Cek apakah weapon di-ban */
/* Check if weapon is banned */
stock IsWeaponBanned(weaponid)
{
    if(weaponid < 1 || weaponid > MAX_WEAPON_ID) return false;
    return g_WeaponBanned[weaponid];
}

// ---------------------------------------------
// WEAPON LEVEL/KEPEMILIKAN REQ (opsional)
// WEAPON LEVEL/OWNERSHIP REQUIREMENT (optional)
// ---------------------------------------------

new g_WeaponMinLevel[MAX_WEAPON_ID+1];

/* Set minimum level suatu weapon */
/* Set minimum level for a weapon */
stock SetWeaponMinLevel(weaponid, level)
{
    if(weaponid >= 1 && weaponid <= MAX_WEAPON_ID)
        g_WeaponMinLevel[weaponid] = level;
}
/* Ambil min level */
/* Get min level of weapon */
stock GetWeaponMinLevel(weaponid)
{
    if(weaponid >= 1 && weaponid <= MAX_WEAPON_ID)
        return g_WeaponMinLevel[weaponid];
    return 0;
}

// ---------------------------------------------
// FAST SAVE/LOAD WEAPON TO/FROM ARRAY/STRING
// ---------------------------------------------

/* Simpan senjata player ke array (weapon[] dan ammo[]) */
/* Save player's weapons to arrays (weapon[] and ammo[]) */
stock SavePlayerWeapons(playerid, weaponidArr[], ammoArr[])
{
    for(new i = 0; i < MAX_WEAPON_SLOTS; i++)
    {
        weaponidArr[i] = GetPlayerWeaponInSlot(playerid, i);
        ammoArr[i]     = GetPlayerAmmoInSlot(playerid, i);
    }
}

/* Beri balik senjata ke player dari array */
/* Give back weapons to player from array */
stock LoadPlayerWeapons(playerid, weaponidArr[], ammoArr[])
{
    RemoveAllWeapons(playerid);
    for(new i = 0; i < MAX_WEAPON_SLOTS; i++)
    {
        if(weaponidArr[i] > 0 && ammoArr[i] > 0)
            GiveWeapon(playerid, weaponidArr[i], ammoArr[i]);
    }
}

/* Simpan weapon ke string (kompatibel database) */
/* Save weapons to string (compatible for database) */
stock WeaponsToString(playerid, str[], len)
{
    new pos = 0;
    for(new i = 0; i < MAX_WEAPON_SLOTS; i++)
    {
        new w = GetPlayerWeaponInSlot(playerid, i);
        new a = GetPlayerAmmoInSlot(playerid, i);
        pos += format(str[pos], len-pos, "%d:%d%s", w, a, (i < (MAX_WEAPON_SLOTS-1))? "|":"");
    }
}
/* Parse string ke array */
/* Parse string to arrays */
stock StringToWeapons(str[], weaponidArr[], ammoArr[])
{
    new temp[8], idx = 0, a, b, p = 0;
    for(new i = 0; i < MAX_WEAPON_SLOTS; i++)
    {
        strmid(temp, str, p, strfind(str, "|", true, p));
        sscanf(temp, "p<:>dd", b, a); // Format: id:ammo
        weaponidArr[i] = b;
        ammoArr[i] = a;
        p = strfind(str, "|", true, p)+1;
    }
}

// ---------------------------------------------
// ANTI CHEAT (EXTRA): Cek ammo/gun give sudden jump
// EXTRA ANTI CHEAT: Detect sudden ammo/weapon jump
// ---------------------------------------------

new g_LastWeaponAmmo[MAX_PLAYERS][MAX_WEAPON_SLOTS];

stock DetectWeaponCheat(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;
    for(new s=0; s<MAX_WEAPON_SLOTS; s++)
    {
        new curammo = GetPlayerAmmoInSlot(playerid, s);
        if(curammo - g_LastWeaponAmmo[playerid][s] > 500) // Sudden ammo increase
        {
            // Bisa trigger alert cheat di sini
            // Cheat alert trigger can be put here
            return 1;
        }
        g_LastWeaponAmmo[playerid][s] = curammo;
    }
    return 0;
}

// ---------------------------------------------
// DAFTAR SENJATA: Looping, Print, List
// WEAPON LISTS: Loop, Print, List
// ---------------------------------------------

/* Print semua weapon id + nama + kategori */
/* Print all weapon id + name + category */
stock PrintAllWeapons(playerid)
{
    new str[64], cat[16];
    for(new i = 1; i <= MAX_WEAPON_ID; i++)
    {
        GetWeaponCategory(i, cat, sizeof(cat));
        format(str, sizeof(str), "ID: %d - %s [%s]", i, WeaponShortName(i), cat);
        SendClientMessage(playerid, -1, str);
    }
}

/* Cari weapon id via nama pendek */
/* Find weapon id by short name */
stock FindWeaponIDByShortName(name[])
{
    for(new i = 1; i <= MAX_WEAPON_ID; i++)
    {
        new shortn[16];
        format(shortn, 16, WeaponShortName(i));
        if(strfind(shortn, name, true) != -1)
            return i;
    }
    return 0;
}

/* List semua weapon yg dimiliki player saat ini return array pointer */
/* List all weapons owned by player currently, returns array pointer */
stock ListPlayerWeapons(playerid, weaponArr[], ammoArr[])
{
    for(new i = 0; i < MAX_WEAPON_SLOTS; i++)
    {
        weaponArr[i] = GetPlayerWeaponInSlot(playerid, i);
        ammoArr[i]   = GetPlayerAmmoInSlot(playerid, i);
    }
}

// ---------------------------------------------
// FITUR KEAMANAN TAMBAHAN
// EXTRA SECURITY FEATURE
// ---------------------------------------------

/* Remove semua banned weapon dari player (panggil tiap spawn) */
/* Remove all banned weapons from player (call at each spawn) */
stock RemoveBannedWeapons(playerid)
{
    for(new s=0; s<MAX_WEAPON_SLOTS; s++)
    {
        new w = GetPlayerWeaponInSlot(playerid, s);
        if(IsWeaponBanned(w)) RemoveWeapon(playerid, w);
    }
}

/*
    ------------------------------------------------------------
    Script weapon_utils ini dibuat oleh Raihan Purnawadi
    Weapon utilities made by Raihan Purnawadi
    Share & modif bebas, Wajib cantumkan kredit author!
    Free to share & modify, credit is mandatory!
    ------------------------------------------------------------
*/


