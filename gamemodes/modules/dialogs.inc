DialogCreate:OfferLogin(playerid)
{
    static const fmt_str[] = "{FFFFFF}Приветствуем, {8477B7}%s{FFFFFF}. Чтобы авторизоваться, введите пароль от аккаунта.";
    new string[sizeof(fmt_str) - 2 + MAX_PLAYER_NAME_SIZE];
    format(string, sizeof(string), fmt_str, g_PlayerData[playerid][E_PLAYER_NAME]);
    Dialog_Open(playerid, Dialog:OfferLogin, DIALOG_STYLE_PASSWORD, "Авторизация", string, "Войти", "Закрыть");
}

DialogResponse:OfferLogin(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        DeletePVar(playerid, "LoginAttempts");
        Kick(playerid);
        return 1;
    }

    if (!mysql_verify_sync(inputtext, g_PlayerData[playerid][E_PLAYER_HASH]))
    {
        SetPVarInt(playerid, "LoginAttempts", GetPVarInt(playerid, "LoginAttempts") + 1);
        new loginAttempts = GetPVarInt(playerid, "LoginAttempts");
        
        if (loginAttempts == 3)
        {
            DeletePVar(playerid, "LoginAttempts");
            Kick(playerid);
            return 1;
        }
        
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Вы ввели неверный пароль от аккаунта. У вас осталось попыток: {FF0000}%d{A8A8A8}.",
        MAX_LOGIN_ATTEMPTS - loginAttempts);
        Dialog_Show(playerid, Dialog:OfferLogin);
        return 1;
    }

    DeletePVar(playerid, "LoginAttempts");
    
    GetPlayerIp(playerid, g_PlayerData[playerid][E_PLAYER_LOGIN_IP]);

    new year, month, day;
    getdate(year, month, day);
    format(g_PlayerData[playerid][E_PLAYER_LOGIN_DATE], MAX_DATE_SIZE, "%02d.%02d.%d", day, month, year);

    new hour, minute, second;
    gettime(hour, minute, second);
    format(g_PlayerData[playerid][E_PLAYER_LOGIN_TIME], MAX_TIME_SIZE, "%02d:%02d:%02d", hour, minute, second);

    mysql_stmt_set_string(g_StmtUpdateLogin, 1, g_PlayerData[playerid][E_PLAYER_LOGIN_IP]);
    mysql_stmt_set_string(g_StmtUpdateLogin, 2, g_PlayerData[playerid][E_PLAYER_LOGIN_DATE]);
    mysql_stmt_set_string(g_StmtUpdateLogin, 3, g_PlayerData[playerid][E_PLAYER_LOGIN_TIME]);
    mysql_stmt_set_int(g_StmtUpdateLogin, 4, g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
    mysql_stmt_execute(g_StmtUpdateLogin);

    mysql_stmt_set_int(g_StmtDataLoading, 1, g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
    mysql_stmt_execute(g_StmtDataLoading, "DataLoading", "d", playerid);
    return 1;
}

DialogCreate:OfferReg(playerid)
{
    static const fmt_str[] = "{FFFFFF}Приветствуем, {8477B7}%s{FFFFFF}. Ваш аккаунт не зарегистрирован.\n"\
        "Чтобы начать играть на нашем сервере, пройдите этап регистрации.\n"\
        "Для начала придумайте пароль, который вы будете вводить перед каждым заходом на сервер.";
    new string[sizeof(fmt_str) - 2 + MAX_PLAYER_NAME_SIZE];
    format(string, sizeof(string), fmt_str, g_PlayerData[playerid][E_PLAYER_NAME]);
    Dialog_Open(playerid, Dialog:OfferReg, DIALOG_STYLE_PASSWORD, "Регистрация", string, "Далее", "Закрыть");
}

DialogResponse:OfferReg(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    if (strlen(inputtext) < MIN_PASSWORD_LEN || strlen(inputtext) > MAX_PASSWORD_LEN)
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Пароль должен быть не меньше {FF0000}%d{A8A8A8} символов и не больше {FF0000}%d{A8A8A8}.",
            MIN_PASSWORD_LEN, MAX_PASSWORD_LEN);
        Dialog_Show(playerid, Dialog:OfferReg);
        return 1;
    }
    
    if (!Regex_Check(inputtext, g_RegexPassword))
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Пароль может состоять из любых символов кроме кириллицы, пробелов и эмодзи.");
        Dialog_Show(playerid, Dialog:OfferReg);
        return 1;
    }

    format(g_PlayerData[playerid][E_PLAYER_PASSWORD], MAX_PASSWORD_SIZE, "%s", inputtext);
    Dialog_Show(playerid, Dialog:ConfirmPassword);
    return 1;
}

DialogCreate:ConfirmPassword(playerid)
{
    Dialog_Open(playerid, Dialog:ConfirmPassword, DIALOG_STYLE_PASSWORD, "Регистрация",
        "{FFFFFF}Введите ваш пароль {8477B7}ещё раз{FFFFFF}, чтобы убедиться в его правильности.", "Далее", "Закрыть");
}

DialogResponse:ConfirmPassword(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    if (strcmp(inputtext, g_PlayerData[playerid][E_PLAYER_PASSWORD]))
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Пароли не совпадают. Попробуйте ещё раз.");
        Dialog_Show(playerid, Dialog:ConfirmPassword);
        return 1;
    }

    Dialog_Show(playerid, Dialog:EnterEmail);
    return 1;
}

DialogCreate:EnterEmail(playerid)
{
    Dialog_Open(playerid, Dialog:EnterEmail, DIALOG_STYLE_INPUT, "Регистрация",
        "{FFFFFF}Введите вашу {8477B7}электронную почту{FFFFFF}.\n\
        Она поможет восстановить ваш пароль в случае, если вы его забудете.", "Далее", "Закрыть");
}

DialogResponse:EnterEmail(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    if (strlen(inputtext) < MIN_EMAIL_LEN || strlen(inputtext) > MAX_EMAIL_LEN)
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Электронная почта должна быть \
            не меньше {FF0000}%d{A8A8A8} символов и не больше {FF0000}%d{A8A8A8}.", MIN_EMAIL_LEN, MAX_EMAIL_LEN);
        Dialog_Show(playerid, Dialog:EnterEmail);
        return 1;
    }

    if (!Regex_Check(inputtext, g_RegexEmail))
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Электронная почта должна быть вида {FF0000}a@b.c{A8A8A8}.");
        Dialog_Show(playerid, Dialog:EnterEmail);
        return 1;
    }

    format(g_PlayerData[playerid][E_PLAYER_EMAIL], MAX_EMAIL_SIZE, "%s", inputtext);
    Dialog_Show(playerid, Dialog:SelectSex);
    return 1;
}

DialogCreate:SelectSex(playerid)
{
    Dialog_Open(playerid, Dialog:SelectSex, DIALOG_STYLE_MSGBOX, "Регистрация",
        "{FFFFFF}Выберите {8477B7}пол {FFFFFF}для вашего персонажа.", "Мужской", "Женский");
}

DialogResponse:SelectSex(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        g_PlayerData[playerid][E_PLAYER_SEX] = CODE_WOMAN;
    }
    else
    {
        g_PlayerData[playerid][E_PLAYER_SEX] = CODE_MAN;
    }

    Dialog_Show(playerid, Dialog:SelectRace);
    return 1;
}

DialogCreate:SelectRace(playerid)
{
    Dialog_Open(playerid, Dialog:SelectRace, DIALOG_STYLE_LIST, "Регистрация",
        "{FFFFFF}1. Европеоидная\n2. Монголоидная\n3. Негроидная", "Далее", "Закрыть");
}

DialogResponse:SelectRace(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    switch (listitem)
    {
        case EUROPEAN_RACE:
        {
            g_PlayerData[playerid][E_PLAYER_RACE] = EUROPEAN_RACE;
        }
        case MONGOLOID_RACE:
        {
            g_PlayerData[playerid][E_PLAYER_RACE] = MONGOLOID_RACE;
        }
        case NEGROID_RACE:
        {
            g_PlayerData[playerid][E_PLAYER_RACE] = NEGROID_RACE;
        }
    }

    mysql_hash(g_PlayerData[playerid][E_PLAYER_PASSWORD], "ConfirmReg", "d", HASH_ARGON2ID, playerid);
    return 1;
}

DialogCreate:OfferAdminLogin(playerid)
{
    Dialog_Open(playerid, Dialog:OfferAdminLogin, DIALOG_STYLE_PASSWORD, "Авторизация в админ-систему",
        "{FFFFFF}Введите {8477B7}пароль {FFFFFF}для авторизации в админ-систему.", "Войти", "Закрыть");
}

DialogResponse:OfferAdminLogin(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        DeletePVar(playerid, "LoginAttempts");
        Kick(playerid);
        return 1;
    }

    if (!mysql_verify_sync(inputtext, g_AdminData[playerid][E_ADMIN_HASH]))
    {
        SetPVarInt(playerid, "LoginAttempts", GetPVarInt(playerid, "LoginAttempts") + 1);
        new loginAttempts = GetPVarInt(playerid, "LoginAttempts");
        
        if (loginAttempts == 3)
        {
            DeletePVar(playerid, "LoginAttempts");
            Kick(playerid);
            return 1;
        }

        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Вы ввели неверный пароль. У вас осталось попыток: {FF0000}%d{A8A8A8}.",
            MAX_LOGIN_ATTEMPTS - loginAttempts);
        Dialog_Show(playerid, Dialog:OfferAdminLogin);
        return 1;
    }

    DeletePVar(playerid, "LoginAttempts");

    GetPlayerIp(playerid, g_AdminData[playerid][E_ADMIN_LOGIN_IP]);

    new year, month, day;
    getdate(year, month, day);
    format(g_AdminData[playerid][E_ADMIN_LOGIN_DATE], MAX_DATE_SIZE, "%02d.%02d.%d", day, month, year);

    new hour, minute, second;
    gettime(hour, minute, second);
    format(g_AdminData[playerid][E_ADMIN_LOGIN_TIME], MAX_TIME_SIZE, "%02d:%02d:%02d", hour, minute, second);

    mysql_stmt_set_string(g_StmtUpdateAdminLogin, 1, g_AdminData[playerid][E_ADMIN_LOGIN_IP]);
    mysql_stmt_set_string(g_StmtUpdateAdminLogin, 2, g_AdminData[playerid][E_ADMIN_LOGIN_DATE]);
    mysql_stmt_set_string(g_StmtUpdateAdminLogin, 3, g_AdminData[playerid][E_ADMIN_LOGIN_TIME]);
    mysql_stmt_set_int(g_StmtUpdateAdminLogin, 4, g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
    mysql_stmt_execute(g_StmtUpdateAdminLogin);

    mysql_stmt_set_int(g_StmtAdminDataLoading, 1, g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
    mysql_stmt_execute(g_StmtAdminDataLoading, "AdminDataLoading", "d", playerid);
    return 1;
}

DialogCreate:OfferAdminReg(playerid)
{
    Dialog_Open(playerid, Dialog:OfferAdminReg, DIALOG_STYLE_PASSWORD, "Регистрация админ-прав",
        "{FFFFFF}Придумайте пароль для авторизации в {8477B7}админ-систему{FFFFFF}.", "Далее", "Закрыть");
}

DialogResponse:OfferAdminReg(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    if (strlen(inputtext) < MIN_PASSWORD_LEN || strlen(inputtext) > MAX_PASSWORD_LEN)
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Пароль должен быть не меньше {FF0000}%d{A8A8A8} символов и не больше {FF0000}%d{A8A8A8}.",
            MIN_PASSWORD_LEN, MAX_PASSWORD_LEN);
        Dialog_Show(playerid, Dialog:OfferAdminReg);
        return 1;
    }
    
    if (!Regex_Check(inputtext, g_RegexPassword))
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Пароль может состоять из любых символов кроме кириллицы, пробелов и эмодзи.");
        Dialog_Show(playerid, Dialog:OfferAdminReg);
        return 1;
    }

    format(g_AdminData[playerid][E_ADMIN_PASSWORD], MAX_PASSWORD_SIZE, "%s", inputtext);
    Dialog_Show(playerid, Dialog:ConfirmAdminPassword);
    return 1;
}

DialogCreate:ConfirmAdminPassword(playerid)
{
    Dialog_Open(playerid, Dialog:ConfirmAdminPassword, DIALOG_STYLE_PASSWORD, "Регистрация админ-прав",
        "{FFFFFF}Введите ваш пароль {8477B7}ещё раз{FFFFFF}, чтобы убедиться в его правильности.", "Далее", "Закрыть");
}

DialogResponse:ConfirmAdminPassword(playerid, response, listitem, inputtext[])
{
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    if (strcmp(inputtext, g_AdminData[playerid][E_ADMIN_PASSWORD]))
    {
        SendClientMessage(playerid, COLOR_RED, "* {A8A8A8}Пароли не совпадают. Попробуйте ещё раз.");
        Dialog_Show(playerid, Dialog:ConfirmAdminPassword);
        return 1;
    }

    mysql_hash(g_AdminData[playerid][E_ADMIN_PASSWORD], "GrantAdmin", "d", HASH_ARGON2ID, playerid);
    return 1;
}