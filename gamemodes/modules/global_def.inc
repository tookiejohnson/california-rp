/*
    DEFINITIONS
*/

#define EOS '\0'
#define EOS_LEN (1)

#define MIN_PASSWORD_LEN (8)
#define MIN_EMAIL_LEN (5)

#define MAX_PASSWORD_LEN (32)
#define MAX_HASH_LEN (97)
#define MAX_EMAIL_LEN (254)
#define MAX_IP_LEN (15)
#define MAX_DATE_LEN (10)
#define MAX_TIME_LEN (8)
#define MAX_PLAYERID_LEN (3)
#define MAX_LOGIN_ATTEMPTS (3)

#define MAX_PLAYER_NAME_SIZE (MAX_PLAYER_NAME + EOS_LEN)
#define MAX_PASSWORD_SIZE (MAX_PASSWORD_LEN + EOS_LEN)
#define MAX_HASH_SIZE (MAX_HASH_LEN + EOS_LEN)
#define MAX_EMAIL_SIZE (MAX_EMAIL_LEN + EOS_LEN)
#define MAX_IP_SIZE (MAX_IP_LEN + EOS_LEN)
#define MAX_DATE_SIZE (MAX_DATE_LEN + EOS_LEN)
#define MAX_TIME_SIZE (MAX_TIME_LEN + EOS_LEN)

#define EUROPEAN_RACE (0)
#define MONGOLOID_RACE (1)
#define NEGROID_RACE (2)

#define COLOR_WHITE 0xFFFFFFFF
#define COLOR_PURPLE 0x8477B7FF
#define COLOR_RED 0xFF0000FF
#define COLOR_GREEN 0x09B000FF
#define COLOR_DARK_GREEN 0x068700FF
#define COLOR_GRAY 0xA8A8A8FF

#define CODE_MAN (0)
#define CODE_WOMAN (1)

#define REG_SKINS_COUNT (5)

/*
    VARIABLES
*/

new MySQL:g_DBHandle;
new Regex:g_RegexPassword;
new Regex:g_RegexEmail;
new g_MenSkins[3][REG_SKINS_COUNT] = {
    {1, 2, 3, 23, 37}, // EUROPEAN_RACE
    {59, 60, 170, 186, 229}, // MONGOLOID_RACE
    {4, 5, 7, 21, 22} // NEGROID_RACE
};
new g_WomenSkins[3][REG_SKINS_COUNT] = {
    {41, 93, 151, 191, 192}, // EUROPEAN_RACE
    {141, 169, 193, 20001, 20002}, // MONGOLOID_RACE
    {9, 12, 190, 215, 298} // NEGROID_RACE
};
new PreparedStatement:g_StmtCheckAccount;
new PreparedStatement:g_StmtUpdateLogin;
new PreparedStatement:g_StmtDataLoading;
new PreparedStatement:g_StmtInsertAccount;
new PreparedStatement:g_StmtCheckAdminRights;
new PreparedStatement:g_StmtUpdateAdminLogin;
new PreparedStatement:g_StmtAdminDataLoading;
new PreparedStatement:g_StmtInsertAdmin;

new Iterator:g_Admin<MAX_PLAYERS>;

/*
    ENUMERATORS
*/

enum E_PLAYER_DATA {
    bool:E_PLAYER_IS_REGISTERED = false,
    E_PLAYER_ACCOUNT_ID,
    E_PLAYER_NAME[MAX_PLAYER_NAME_SIZE],
    E_PLAYER_PASSWORD[MAX_PASSWORD_SIZE],
    E_PLAYER_HASH[MAX_HASH_SIZE],
    E_PLAYER_EMAIL[MAX_EMAIL_SIZE],
    E_PLAYER_REG_IP[MAX_IP_SIZE],
    E_PLAYER_REG_DATE[MAX_DATE_SIZE],
    E_PLAYER_REG_TIME[MAX_TIME_SIZE],
    E_PLAYER_LOGIN_IP[MAX_IP_SIZE],
    E_PLAYER_LOGIN_DATE[MAX_DATE_SIZE],
    E_PLAYER_LOGIN_TIME[MAX_TIME_SIZE],
    E_PLAYER_SEX,
    E_PLAYER_RACE,
    E_PLAYER_SKIN,
    E_PLAYER_ADMIN_LEVEL
}
new g_PlayerData[MAX_PLAYERS][E_PLAYER_DATA];
new const g_EmptyPlayerData[E_PLAYER_DATA];

enum E_ADMIN_DATA {
    bool:E_ADMIN_IS_GRANTED = false,
    E_ADMIN_ADMIN_ID,
    E_ADMIN_ACCOUNT_ID,
    E_ADMIN_NAME[MAX_PLAYER_NAME_SIZE],
    E_ADMIN_PASSWORD[MAX_PASSWORD_SIZE],
    E_ADMIN_HASH[MAX_HASH_SIZE],
    E_ADMIN_GRANT_IP[MAX_IP_SIZE],
    E_ADMIN_GRANT_DATE[MAX_DATE_SIZE],
    E_ADMIN_GRANT_TIME[MAX_TIME_SIZE],
    E_ADMIN_LOGIN_IP[MAX_IP_SIZE],
    E_ADMIN_LOGIN_DATE[MAX_DATE_SIZE],
    E_ADMIN_LOGIN_TIME[MAX_TIME_SIZE]
}
new g_AdminData[MAX_PLAYERS][E_ADMIN_DATA];
new const g_EmptyAdminData[E_ADMIN_DATA];