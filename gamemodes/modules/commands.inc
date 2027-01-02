CMD:grant(playerid, params[])
{
	new adminLevel;

	if (sscanf(params, "d", adminLevel))
	{
		SendClientMessage(playerid, COLOR_RED, "* {FFFFFF}Используйте: /grant [уровень админ-прав].");
		return 1;
	}

	new PreparedStatement:st = mysql_prepare(g_DBHandle, "UPDATE `accounts` SET `admin_level` = ? WHERE `account_id` = ?");
	mysql_stmt_set_int(st, 1, adminLevel);
	mysql_stmt_set_int(st, 2, g_PlayerData[playerid][E_PLAYER_ACCOUNT_ID]);
	mysql_stmt_execute(st);
	mysql_stmt_close(st);
	Dialog_Show(playerid, Dialog:OfferAdminReg);
	return 1;
}