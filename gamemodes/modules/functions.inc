stock ConnectDB()
{
    new MySQLConfig:cfg = mysql_config_create();
    mysql_config_set(cfg, SSL_MODE, SSL_MODE_REQUIRED);
    g_DBHandle = mysql_connect("${DB_HOST}", "${DB_USER}", "${DB_PASSWORD}", "${DB_DATABASE}", cfg);

    if (g_DBHandle == MYSQL_INVALID_HANDLE)
    {
        print("Failed to connect to MySQL.");
        return 1;
    }
    
    print("Connected to MySQL.");
    return 1;
}

forward CheckAccount(playerid);
public CheckAccount(playerid)
{
    new rows;
    mysql_rs_row_count(rows);
    
    if (rows > 0)
    {
        mysql_rs_get_int_by(0, "account_id", g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
        mysql_rs_get_string_by(0, "hash", g_PlayerData[playerid][E_PLAYER_HASH]);
        Dialog_Show(playerid, Dialog:OfferLogin);
    }
    else
    {
        Dialog_Show(playerid, Dialog:OfferReg);
    }
    return 1;
}

forward DataLoading(playerid);
public DataLoading(playerid)
{
    if (g_PlayerData[playerid][E_PLAYER_IS_REGISTERED])
    {
        g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID] = mysql_rs_insert_id();
        SendClientMessage(playerid, COLOR_PURPLE, "* {FFFFFF}Вы {8477B7}успешно {FFFFFF}зарегистрировались на нашем сервере. Приятной игры!");
    }
    else
    {
        mysql_rs_get_string_by(0, "email", g_PlayerData[playerid][E_PLAYER_EMAIL]);
        mysql_rs_get_string_by(0, "reg_ip", g_PlayerData[playerid][E_PLAYER_REG_IP]);
        mysql_rs_get_string_by(0, "reg_date", g_PlayerData[playerid][E_PLAYER_REG_DATE]);
        mysql_rs_get_string_by(0, "reg_time", g_PlayerData[playerid][E_PLAYER_REG_TIME]);
        mysql_rs_get_int_by(0, "sex", g_PlayerData[playerid][E_PLAYER_SEX]);
        mysql_rs_get_int_by(0, "race", g_PlayerData[playerid][E_PLAYER_RACE]);
        mysql_rs_get_int_by(0, "skin", g_PlayerData[playerid][E_PLAYER_SKIN]);
        mysql_rs_get_int_by(0, "admin_level", g_PlayerData[playerid][E_PLAYER_ADMIN_LEVEL]);
        SendClientMessage(playerid, COLOR_PURPLE, "* {FFFFFF}Вы {8477B7}успешно {FFFFFF}авторизовались на сервере. Приятной игры!");
    }

    SetSpawnInfo(playerid, NO_TEAM, g_PlayerData[playerid][E_PLAYER_SKIN], 1685.6041, -2332.9954, 13.5469, 0.0000,
        WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    SpawnPlayer(playerid);

    if (g_PlayerData[playerid][E_PLAYER_ADMIN_LEVEL])
    {
        mysql_stmt_set_int(g_StmtCheckAdminRights, 1, g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
        mysql_stmt_execute(g_StmtCheckAdminRights, "ShowAdminLogin", "d", playerid);
    }

    return 1;
}

forward ConfirmReg(playerid, const hash[]);
public ConfirmReg(playerid, const hash[])
{
    new race = g_PlayerData[playerid][E_PLAYER_RACE];
    
    switch (g_PlayerData[playerid][E_PLAYER_SEX])
    {
        case CODE_MAN:
        {
            g_PlayerData[playerid][E_PLAYER_SKIN] = g_MenSkins[race][random(REG_SKINS_COUNT)];
        }
        case CODE_WOMAN:
        {
            g_PlayerData[playerid][E_PLAYER_SKIN] = g_WomenSkins[race][random(REG_SKINS_COUNT)];
        }
    }

    GetPlayerIp(playerid, g_PlayerData[playerid][E_PLAYER_REG_IP]);

    new year, month, day;
    getdate(year, month, day);
    format(g_PlayerData[playerid][E_PLAYER_REG_DATE], MAX_DATE_SIZE, "%02d.%02d.%d", day, month, year);

    new hour, minute, second;
    gettime(hour, minute, second);
    format(g_PlayerData[playerid][E_PLAYER_REG_TIME], MAX_TIME_SIZE, "%02d:%02d:%02d", hour, minute, second);

    format(g_PlayerData[playerid][E_PLAYER_HASH], MAX_HASH_SIZE, "%s", hash);
    format(g_PlayerData[playerid][E_PLAYER_LOGIN_IP], MAX_IP_SIZE, "%s", g_PlayerData[playerid][E_PLAYER_REG_IP]);
    format(g_PlayerData[playerid][E_PLAYER_LOGIN_DATE], MAX_DATE_SIZE, "%s", g_PlayerData[playerid][E_PLAYER_REG_DATE]);
    format(g_PlayerData[playerid][E_PLAYER_LOGIN_TIME], MAX_TIME_SIZE, "%s", g_PlayerData[playerid][E_PLAYER_REG_TIME]);

    mysql_stmt_set_string(g_StmtInsertAccount, 1, g_PlayerData[playerid][E_PLAYER_NAME]);
    mysql_stmt_set_string(g_StmtInsertAccount, 2, g_PlayerData[playerid][E_PLAYER_HASH]);
    mysql_stmt_set_string(g_StmtInsertAccount, 3, g_PlayerData[playerid][E_PLAYER_EMAIL]);
    mysql_stmt_set_string(g_StmtInsertAccount, 4, g_PlayerData[playerid][E_PLAYER_REG_IP]);
    mysql_stmt_set_string(g_StmtInsertAccount, 5, g_PlayerData[playerid][E_PLAYER_REG_DATE]);
    mysql_stmt_set_string(g_StmtInsertAccount, 6, g_PlayerData[playerid][E_PLAYER_REG_TIME]);
    mysql_stmt_set_string(g_StmtInsertAccount, 7, g_PlayerData[playerid][E_PLAYER_LOGIN_IP]);
    mysql_stmt_set_string(g_StmtInsertAccount, 8, g_PlayerData[playerid][E_PLAYER_LOGIN_DATE]);
    mysql_stmt_set_string(g_StmtInsertAccount, 9, g_PlayerData[playerid][E_PLAYER_LOGIN_TIME]);
    mysql_stmt_set_int(g_StmtInsertAccount, 10, g_PlayerData[playerid][E_PLAYER_SEX]);
    mysql_stmt_set_int(g_StmtInsertAccount, 11, g_PlayerData[playerid][E_PLAYER_RACE]);
    mysql_stmt_set_int(g_StmtInsertAccount, 12, g_PlayerData[playerid][E_PLAYER_SKIN]);
    mysql_stmt_execute(g_StmtInsertAccount, "DataLoading", "d", playerid);

    g_PlayerData[playerid][E_PLAYER_IS_REGISTERED] = true;
    return 1;
}

forward GrantAdmin(playerid, const hash[]);
public GrantAdmin(playerid, const hash[])
{
    GetPlayerIp(playerid, g_AdminData[playerid][E_ADMIN_GRANT_IP]);

    new day, month, year;
    getdate(year, month, day);
    format(g_AdminData[playerid][E_ADMIN_GRANT_DATE], MAX_DATE_SIZE, "%02d.%02d.%d", day, month, year);

    new hour, minute, second;
    gettime(hour, minute, second);
    format(g_AdminData[playerid][E_ADMIN_GRANT_TIME], MAX_TIME_SIZE, "%02d:%02d:%02d", hour, minute, second);

    g_AdminData[playerid][E_ADMIN_ACCOUNT_ID] = g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID];
    format(g_AdminData[playerid][E_ADMIN_NAME], MAX_PLAYER_NAME_SIZE, "%s", g_PlayerData[playerid][E_PLAYER_NAME]);
    format(g_AdminData[playerid][E_ADMIN_HASH], MAX_HASH_SIZE, "%s", hash);
    format(g_AdminData[playerid][E_ADMIN_LOGIN_IP], MAX_IP_SIZE, "%s", g_AdminData[playerid][E_ADMIN_GRANT_IP]);
    format(g_AdminData[playerid][E_ADMIN_LOGIN_DATE], MAX_DATE_SIZE, "%s", g_AdminData[playerid][E_ADMIN_GRANT_DATE]);
    format(g_AdminData[playerid][E_ADMIN_LOGIN_TIME], MAX_TIME_SIZE, "%s", g_AdminData[playerid][E_ADMIN_GRANT_TIME]);

    mysql_stmt_set_int(g_StmtInsertAdmin, 1, g_AdminData[playerid][E_ADMIN_ACCOUNT_ID]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 2, g_AdminData[playerid][E_ADMIN_NAME]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 3, g_AdminData[playerid][E_ADMIN_HASH]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 4, g_AdminData[playerid][E_ADMIN_GRANT_IP]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 5, g_AdminData[playerid][E_ADMIN_GRANT_DATE]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 6, g_AdminData[playerid][E_ADMIN_GRANT_TIME]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 7, g_AdminData[playerid][E_ADMIN_GRANT_IP]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 8, g_AdminData[playerid][E_ADMIN_GRANT_DATE]);
    mysql_stmt_set_string(g_StmtInsertAdmin, 9, g_AdminData[playerid][E_ADMIN_GRANT_TIME]);
    mysql_stmt_execute(g_StmtInsertAdmin, "AdminDataLoading", "d", playerid);

    g_AdminData[playerid][E_ADMIN_IS_GRANTED] = true;
    return 1;
}

forward ShowAdminLogin(playerid);
public ShowAdminLogin(playerid)
{
    new rows;
    mysql_rs_row_count(rows);

    if (rows > 0)
    {
        mysql_rs_get_string_by(0, "hash", g_AdminData[playerid][E_ADMIN_HASH]);
        Dialog_Show(playerid, Dialog:OfferAdminLogin);
    }
    else
    {
        Dialog_Show(playerid, Dialog:OfferAdminReg);
    }

    return 1;
}

forward AdminDataLoading(playerid);
public AdminDataLoading(playerid)
{
    if (g_AdminData[playerid][E_ADMIN_IS_GRANTED])
    {
        g_AdminData[playerid][E_ADMIN_ADMIN_ID] = mysql_rs_insert_id();
    }
    else
    {
        mysql_rs_get_int_by(0, "admin_id", g_AdminData[playerid][E_ADMIN_ADMIN_ID]);
        format(g_AdminData[playerid][E_ADMIN_NAME], MAX_PLAYER_NAME_SIZE, "%s", g_PlayerData[playerid][E_PLAYER_NAME]);
        mysql_rs_get_string_by(0, "grant_ip", g_AdminData[playerid][E_ADMIN_GRANT_IP]);
        mysql_rs_get_string_by(0, "grant_date", g_AdminData[playerid][E_ADMIN_GRANT_DATE]);
        mysql_rs_get_string_by(0, "grant_time", g_AdminData[playerid][E_ADMIN_GRANT_TIME]);
    }

    Iter_Add(g_Admin, playerid);

    static const fmt_str[] = "[A-LOGIN] {068700}%s[%d] {09B000}авторизовался в админ-систему (IP: {068700}%s{09B000}).";
    new string[sizeof(fmt_str) + (-2 + MAX_PLAYER_NAME) + (-2 + MAX_PLAYERID_LEN) + (-2 + MAX_IP_SIZE)];
    format(string, sizeof(string), fmt_str, g_AdminData[playerid][E_ADMIN_NAME], playerid, g_AdminData[playerid][E_ADMIN_LOGIN_IP]);
    SendClientMessageToAdmin(COLOR_GREEN, string);
    return 1;
}

stock ClearPlayerData(playerid)
{
    g_PlayerData[playerid] = g_EmptyPlayerData;
	g_AdminData[playerid] = g_EmptyAdminData;
	DeletePVar(playerid, "LoginAttempts");
	Iter_Remove(g_Admin, playerid);
    return 1;
}

stock SendClientMessageToAdmin(color, const string[])
{
    foreach (new i : g_Admin)
    {
        SendClientMessage(i, color, string);
    }
    return 1;
}