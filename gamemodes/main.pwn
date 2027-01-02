#include <open.mp>
#include <omp-mysql>
#include <mapandreas>
#include <mdialog>
#include <Pawn.Regex>
#include <foreach>
#include <sscanf2>
#include <Pawn.CMD>

#include "modules/global_def.inc"
#include "modules/dialogs.inc"
#include "modules/functions.inc"

main() {}

public OnGameModeInit()
{
	ConnectDB();
	
	MapAndreas_Init(MAP_ANDREAS_MODE_FULL, "scriptfiles/SAFull.hmap");

	g_RegexPassword = Regex_New("^[a-zA-Z0-9!@#$%^&*()_+\\-=\\[\\]{};:',.<>?/\\\\|`~]+$");
	g_RegexEmail = Regex_New("^[^\\s@]+@[^\\s@]+\\.[^\\s@]+$");

	g_StmtCheckAccount = mysql_prepare(g_DBHandle, "SELECT `account_id`, `hash` FROM `accounts` WHERE `name` = ?");
	g_StmtUpdateLogin = mysql_prepare(g_DBHandle, "UPDATE `accounts` SET `login_ip` = ?, `login_date` = ?, \
		`login_time` = ? WHERE `account_id` = ?");
	g_StmtDataLoading = mysql_prepare(g_DBHandle, "SELECT `email`, `reg_ip`, `reg_date`, `reg_time`, \
		`sex`, `race`, `skin`, `admin_level` FROM `accounts` WHERE `account_id` = ?");
	g_StmtInsertAccount = mysql_prepare(g_DBHandle, "INSERT INTO `accounts` (name, hash, email, reg_ip, reg_date, \
		reg_time, login_ip, login_date, login_time, sex, race, skin) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
	g_StmtCheckAdminRights = mysql_prepare(g_DBHandle, "SELECT `hash` FROM `admins` WHERE `account_id` = ?");
	g_StmtUpdateAdminLogin = mysql_prepare(g_DBHandle, "UPDATE `admins` SET `login_ip` = ?, `login_date` = ?, \
	`login_time` = ? WHERE `account_id` = ?");
	g_StmtAdminDataLoading = mysql_prepare(g_DBHandle, "SELECT `admin_id`, `grant_ip`, `grant_date`, `grant_time` FROM `admins` \
		WHERE `account_id` = ?");
	g_StmtInsertAdmin = mysql_prepare(g_DBHandle, "INSERT INTO `admins` (account_id, name, hash, grant_ip, grant_date, grant_time, \
        login_ip, login_date, login_time) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)");

	AddCharModel(91, 20001, "skin_20001.dff", "skin_20001.txd");
	AddCharModel(91, 20002, "skin_20002.dff", "skin_20002.txd");
	return 1;
}

public OnGameModeExit()
{
	mysql_stmt_close(g_StmtCheckAccount);
	mysql_stmt_close(g_StmtUpdateLogin);
	mysql_stmt_close(g_StmtDataLoading);
	mysql_stmt_close(g_StmtInsertAccount);
	mysql_stmt_close(g_StmtCheckAdminRights);
	mysql_stmt_close(g_StmtUpdateAdminLogin);
	mysql_stmt_close(g_StmtAdminDataLoading);
	mysql_stmt_close(g_StmtInsertAdmin);

	mysql_close(g_DBHandle);
	return 1;
}

public OnPlayerConnect(playerid)
{
	ClearPlayerData(playerid);

	GetPlayerName(playerid, g_PlayerData[playerid][E_PLAYER_NAME]);
	mysql_stmt_set_string(g_StmtCheckAccount, 1, g_PlayerData[playerid][E_PLAYER_NAME]);
	mysql_stmt_execute(g_StmtCheckAccount, "CheckAccount", "d", playerid);
	return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
	ClearPlayerData(playerid);
	return 1;
}

public OnPlayerRequestClass(playerid, classid)
{
	return 1;
}

public OnPlayerSpawn(playerid)
{
	return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	return 1;
}

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	return 1;
}

public OnPlayerExitVehicle(playerid, vehicleid)
{
	return 1;
}

public OnVehicleSpawn(vehicleid)
{
	return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
	return 1;
}

public OnPlayerRequestSpawn(playerid)
{
	return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
	return 0;
}

public OnPlayerText(playerid, text[])
{
	return 1;
}

public OnPlayerUpdate(playerid)
{
	return 1;
}

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	return 1;
}

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{
	return 1;
}

public OnPlayerLeaveCheckpoint(playerid)
{
	return 1;
}

public OnPlayerEnterRaceCheckpoint(playerid)
{
	return 1;
}

public OnPlayerLeaveRaceCheckpoint(playerid)
{
	return 1;
}

public OnPlayerGiveDamageActor(playerid, damaged_actorid, Float:amount, WEAPON:weaponid, bodypart)
{
	return 1;
}

public OnActorStreamIn(actorid, forplayerid)
{
	return 1;
}

public OnActorStreamOut(actorid, forplayerid)
{
	return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	return 1;
}

public OnPlayerEnterGangZone(playerid, zoneid)
{
	return 1;
}

public OnPlayerLeaveGangZone(playerid, zoneid)
{
	return 1;
}

public OnPlayerEnterPlayerGangZone(playerid, zoneid)
{
	return 1;
}

public OnPlayerLeavePlayerGangZone(playerid, zoneid)
{
	return 1;
}

public OnPlayerClickGangZone(playerid, zoneid)
{
	return 1;
}

public OnPlayerClickPlayerGangZone(playerid, zoneid)
{
	return 1;
}

public OnPlayerSelectedMenuRow(playerid, row)
{
	return 1;
}

public OnPlayerExitedMenu(playerid)
{
	return 1;
}

public OnClientCheckResponse(playerid, actionid, memaddr, retndata)
{
	return 1;
}

public OnRconLoginAttempt(ip[], password[], success)
{
	return 1;
}

public OnPlayerFinishedDownloading(playerid, virtualworld)
{
	return 1;
}

public OnPlayerRequestDownload(playerid, DOWNLOAD_REQUEST:type, crc)
{
	return 1;
}

public OnRconCommand(cmd[])
{
	return 0;
}

public OnPlayerSelectObject(playerid, SELECT_OBJECT:type, objectid, modelid, Float:fX, Float:fY, Float:fZ)
{
	return 1;
}

public OnPlayerEditObject(playerid, playerobject, objectid, EDIT_RESPONSE:response, Float:fX, Float:fY, Float:fZ, Float:fRotX, Float:fRotY, Float:fRotZ)
{
	return 1;
}

public OnPlayerEditAttachedObject(playerid, EDIT_RESPONSE:response, index, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ, Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
	return 1;
}

public OnObjectMoved(objectid)
{
	return 1;
}

public OnPlayerObjectMoved(playerid, objectid)
{
	return 1;
}

public OnPlayerPickUpPickup(playerid, pickupid)
{
	return 1;
}

public OnPlayerPickUpPlayerPickup(playerid, pickupid)
{
	return 1;
}

public OnPickupStreamIn(pickupid, playerid)
{
	return 1;
}

public OnPickupStreamOut(pickupid, playerid)
{
	return 1;
}

public OnPlayerPickupStreamIn(pickupid, playerid)
{
	return 1;
}

public OnPlayerPickupStreamOut(pickupid, playerid)
{
	return 1;
}

public OnPlayerStreamIn(playerid, forplayerid)
{
	return 1;
}

public OnPlayerStreamOut(playerid, forplayerid)
{
	return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
	return 1;
}

public OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
	return 1;
}

public OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)
{
	return 1;
}

public OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	return 1;
}

public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ)
{
	if (!g_PlayerData[playerid][E_PLAYER_ADMIN_LEVEL])
	{
		return 1;
	}

	new Float:posZ;

	if (MapAndreas_FindZ_For2DCoord(fX, fY, posZ))
	{
		SetPlayerPos(playerid, fX, fY, posZ + 1.0);
	}
	else
	{
		SetPlayerPos(playerid, fX, fY, 1.0);
	}

	return 1;
}

public OnIncomingConnection(playerid, ip_address[], port)
{
	return 1;
}

public OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
	return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	return 1;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
	return 1;
}

public OnTrailerUpdate(playerid, vehicleid)
{
	return 1;
}

public OnVehicleSirenStateChange(playerid, vehicleid, newstate)
{
	return 1;
}

public OnVehicleStreamIn(vehicleid, forplayerid)
{
	return 1;
}

public OnVehicleStreamOut(vehicleid, forplayerid)
{
	return 1;
}

public OnVehicleMod(playerid, vehicleid, componentid)
{
	return 1;
}

public OnEnterExitModShop(playerid, enterexit, interiorid)
{
	return 1;
}

public OnVehiclePaintjob(playerid, vehicleid, paintjobid)
{
	return 1;
}

public OnVehicleRespray(playerid, vehicleid, color1, color2)
{
	return 1;
}

public OnVehicleDamageStatusUpdate(vehicleid, playerid)
{
	return 1;
}

public OnUnoccupiedVehicleUpdate(vehicleid, playerid, passenger_seat, Float:new_x, Float:new_y, Float:new_z, Float:vel_x, Float:vel_y, Float:vel_z)
{
	return 1;
}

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