#include "battle_interface\ispyglass\helpers.c"

// Sith Переделка для CLE
#define ISG_CHARGE_BALLS		0
#define ISG_CHARGE_GRAPES		1
#define ISG_CHARGE_KNIPPELS		2
#define ISG_CHARGE_BOMBS		3

object objISpyGlass;
object BI_TargetPanelData;

void InterfaceSpyGlassInit(bool bNet)
{
	FillISpyGlassParameters();
	CreateEntity(&objISpyGlass,"ispyglass");
	DeleteAttribute(&objISpyGlass,"parameters");
	TelescopeInitParameters(&Telescope);

	LayerAddObject(SEA_EXECUTE,&objISpyGlass,-1);
	LayerAddObject(SEA_REALIZE,&objISpyGlass,-1);
	SetEventHandler("SetTelescopeInfo","SetSpyGlassData",0);
	SetEventHandler("BI_GetTargetPanelData","BI_GetTargetPanelData",0);
		
	SetEventHandler("ReleaseTelescopeInfo","ResetSpyGlassData",0);
	SetEventHandler("BI_VISIBLE","CheckInterfaceVisible",0);
}

void InterfaceSpyGlassRelease()
{
	DelEventHandler("BI_VISIBLE","CheckInterfaceVisible");
	DelEventHandler("ReleaseTelescopeInfo","ResetSpyGlassData");
	DelEventHandler("SetTelescopeInfo","SetSpyGlassData");
	DelEventHandler("BI_GetTargetPanelData","BI_GetTargetPanelData");
	DeleteAttribute(&BI_TargetPanelData, "");
	DeleteClass(&objISpyGlass);
}

ref BI_GetTargetPanelData()
{
	int chrIdx = GetEventData();
	DeleteAttribute(&BI_TargetPanelData, "");
	SPGL_CollectTargetData(chrIdx, true);
	return &BI_TargetPanelData;
}

void CheckInterfaceVisible()
{
	int vtype = GetEventData();
	if(vtype!=0) ResetSpyGlassData();
}

void SetSpyGlassData()
{
	int chrIdx = GetEventData();
	SPGL_CollectTargetData(chrIdx, false);
}

// Both interfaces share every spyglass visibility rule and crew-estimate cache.
void SPGL_CollectTargetData(int chrIdx, bool panelOnly)
{
	if (chrIdx < 0 || chrIdx >= MAX_CHARACTERS) return;

	string sTextureName = "interfaces\le\battle_interface\ship_icons2.tga";
	string sBackCapTextureName = "interfaces\le\battle_interface\shipbackicon1.tga";
	float uvLeft = 0;
	float uvTop = 0;
	float uvRight = 0.125;
	float uvBottom = 0.125;

	int	shipHull = -1;
	int shipSail = -1;
	string shipCrew = "";
	int shipCannons = -1;
	int shipMaxCannons = -1;
	int shipCharge = -1;
	int shipNation = -1;
	int shipClass = 1;
	float shipSpeed = -1.0;
	string shipName = "";
	string shipType = "";
	int nSpec = -1;
	int nTrait = -1;
	int nWealth = -1;
	string sWealth = "";
	bool isFort;

	object tmpobj;
	aref arScopeItm;
	int tmpCharge;
	
	ref chref = GetCharacter(chrIdx);

	if(Items_FindItem( GetCharacterEquipByGroup(pchar,SPYGLASS_ITEM_TYPE), &arScopeItm) < 0)
    {
        makearef(arScopeItm,tmpobj);
    }

	if(!CheckAttribute(arScopeItm, "scope.show.nation") || int(arScopeItm.scope.show.nation)!= 0)
	{
		shipNation = int(chref.nation);
	}

	int nSailState = Ship_GetSailMode(Ship_GetSailState(chref));
	
	int nFace = int(chref.faceID);
//	Log_SetStringToLog("FaceID : " + nFace);
	string sCaptainName = GetCharacterFullName(chref.id);
	string sCaptainPerk = "";
	string sChargeName = "";
	int nDefenceSkill = GetSkillAfterPenalty(chref,SKILL_DEFENCE);   // защита
	int nCannonSkill = GetSkillAfterPenalty(chref,SKILL_CANNONS); // орудия
	int nNavigationSkill = GetSkillAfterPenalty(chref,SKILL_SAILING);  // навигация
	int nBoardingSkill = GetSkillAfterPenalty(chref,SKILL_GRAPPLING);    // абордаж
	bool bSurrender = false;    // Око Мертвеца
	if( !CheckAttribute(arScopeItm,"scope.show.captain_skills") || int(arScopeItm.scope.show.captain_skills)==0 ) {
		nDefenceSkill = -1;
		nCannonSkill = -1;
		nNavigationSkill = -1;
		nBoardingSkill = -1;
	}
	// Warship 08.07.09 Запрет спуска парусов
	// Показываем всегда иконку полных парусов, без этого - прыгает
	if(CheckAttribute(chref, "CanDropSails") && !int(chref.CanDropSails))
	{
		nSailState = SHIP_SAIL_MODE_FULL;
	}
	
	// Кэп "Мэри Селест" - его как бы и нету, поэтому показываем нули
	if((chref.ID == "MaryCelesteCapitan") || (CheckAttribute(pchar,"GenQuest.ShipSituation.Explosion")))
	{
		// Показываем нули в скилах
		nDefenceSkill = 0;
		nCannonSkill = 0;
		nNavigationSkill = 0;
		nBoardingSkill = 0;
	}

	// смотрим на форт
	if(CheckAttribute(chref,"Ship.Type")) 
	{
		int iShip = int(chref.Ship.Type);
		if (iShip != SHIP_NOTUSED)
		{
			iShip = int(RealShips[iShip].basetype);
			if(ShipsTypes[iShip].name == "fort")
			{
				isFort = true;
				if (CheckAttribute(arScopeItm,"scope.show.ship_type") && int(arScopeItm.scope.show.ship_type)!=0 )
				{
					shipType = XI_ConvertString("Fort_Name");//boal fix
				}
				// boal -->
				if (CheckAttribute(arScopeItm,"scope.show.ship_name") && int(arScopeItm.scope.show.ship_name)!=0 )
				{
					shipName =  chref.Ship.Name;
				}
				// boal <--
				if (CheckAttribute(arScopeItm,"scope.show.cannons") && int(arScopeItm.scope.show.cannons)!=0 ) {
					shipCannons = Fort_GetCannonsQuantity(chref);
					if( !CheckAttribute(chref, "fort.Cannons.Quantity") ) {shipMaxCannons=0;}
					else {shipMaxCannons = int(chref.Fort.Cannons.Quantity);}
				}
				shipCrew = SPGL_GetAproximateCrewQuantity(chref, arScopeItm);

				if( CheckAttribute(chref,"ship.hp") && CheckAttribute(chref,"fort.hp") && float(chref.Fort.hp)>0.0 ) {
					shipHull = int( float(chref.ship.hp)/float(chref.Fort.hp) * 100.0 );
				} else {
					shipHull = 100;
				}

				if (CheckAttribute(arScopeItm,"scope.show.charge") && int(arScopeItm.scope.show.charge)!=0 )
				{
					tmpCharge = int(chref.Ship.Cannons.Charge.Type);
					switch(tmpCharge)
					{
						case GOOD_BALLS:
							 shipCharge=0;
							 sChargeName = XI_ConvertString("Balls");
							 break;
						case GOOD_GRAPES:
							 shipCharge=3;
							 sChargeName = XI_ConvertString("Grapes");
							 break;
						case GOOD_KNIPPELS:
							 shipCharge=2;
							 sChargeName = XI_ConvertString("Knippels");
							 break;
						case GOOD_BOMBS:
							 shipCharge=1;
							 sChargeName = XI_ConvertString("Bombs");
							 break;
					}
				}
	
				sTextureName = "interfaces\le\battle_interface\list_icons.tga";
				uvLeft = 0.8164;
				uvTop = 0.3828;
				uvRight = 0.8710;
				uvBottom = 0.4921;
				nSailState = -1;
			}
			// смотрим на корабль
			else
			{
				isFort = false;
				GetTextureUVForShip(iShip, &uvLeft, &uvTop, &uvRight, &uvBottom);

				shipClass = GetCharacterShipClass(chref);
				
				ref refShip;
				makeref(refShip, ShipsTypes[int(RealShips[int(chref.Ship.Type)].basetype)]);
				if (CheckAttribute(refShip, "modname"))
				{
					string largeFilePath = "interfaces\le\battle_interface\mods\"+refShip.modname+"\ship_icons2.tga.tx";
					sTextureName = largeFilePath;
				}
	
				string portrait = GetCustomShipPortrait(true, chref);
				if (portrait != "")
				{
					sTextureName = portrait;
					uvLeft = 0.0;
					uvTop = 0.0;
					uvRight = 1.0;
					uvBottom = 1.0;
				}

				if (CheckAttribute(arScopeItm,"scope.show.cannons") && int(arScopeItm.scope.show.cannons)!=0 )
				{
					shipCannons = GetIntactCannonQuantity(chref);
					shipMaxCannons = GetCannonQuantity(chref);
				}
				if (CheckAttribute(arScopeItm,"scope.show.ship_name") && int(arScopeItm.scope.show.ship_name)!=0 )
				{
					shipName =  chref.Ship.Name;
				}
				if (CheckAttribute(arScopeItm,"scope.show.ship_type") && int(arScopeItm.scope.show.ship_type)!=0 )
				{
					shipType = XI_ConvertString(GetShipTypeName(chref));
					if (!isFort && CheckOfficersPerkEnable("QuickGlance")) shipType += QuickGlanceText(chref);
				}		

				shipHull = int(GetHullPercent(chref));
				if (!isFort && CheckOfficersPerkEnable("TrainedEye"))
				{
					nWealth = 0;
					sWealth += TrainedEyeText(chref);
				}
				if (CheckAttribute(arScopeItm,"scope.show.sail") && int(arScopeItm.scope.show.sail) == true )
				{
					shipSail = int(GetSailPercent(chref));
				}

				shipCrew = SPGL_GetAproximateCrewQuantity(chref, arScopeItm);

				if (CheckAttribute(arScopeItm,"scope.show.speed") && int(arScopeItm.scope.show.speed) == true)
				{
					shipSpeed = float(chref.Ship.speed.z) * float(BattleInterface.ShipSpeedScaler);
				}
				if (CheckAttribute(arScopeItm,"scope.show.charge") && int(arScopeItm.scope.show.charge) == true )
				{
					tmpCharge = int(chref.Ship.Cannons.Charge.Type);
					switch(tmpCharge)
					{
						case GOOD_BALLS:
							 shipCharge=0;
							 sChargeName = XI_ConvertString("Balls");
							 break;
						case GOOD_GRAPES:
							 shipCharge=3;
							 sChargeName = XI_ConvertString("Grapes");
							 break;
						case GOOD_KNIPPELS:
							 shipCharge=2;
							 sChargeName = XI_ConvertString("Knippels");
							 break;
						case GOOD_BOMBS:
							 shipCharge=1;
							 sChargeName = XI_ConvertString("Bombs");
							 break;
					}
				}
				if (CheckAttribute(arScopeItm,"scope.show.CheckSurrender") && int(arScopeItm.scope.show.CheckSurrender) != 0)
				{
					if (panelOnly)
					{
						// CheckForSurrender writes BoardingFaith; keep this HUD query read-only.
						object surrenderPreview;
						CopyAttributes(&surrenderPreview, chref);
						bSurrender = !("DontRansackCaptain" in chref) && CheckForSurrender(pchar, &surrenderPreview, 1);
					}
					else
					{
						bSurrender = !CheckAttribute(chref, "DontRansackCaptain") && CheckForSurrender(pchar, chref, 1);
					}
				}
			}
		}
	}
	string cannonIcon = "";
	string cannonCaliber = "";
	if (CheckAttribute(arScopeItm,"scope.show.cannontype") && int(arScopeItm.scope.show.cannontype)== true)
	{
		string CannonTypeName = "";
		
		int cannonIdx = GetCannonTypeByBort(chref, "cannonl");
		int cannonGoodIdx = GetCannonGoodsIdxByType(cannonIdx);
		
		
		if (cannonGoodIdx != -1)
		{
			string cannonString = Goods[cannonGoodIdx].Name;
			
			if (int(Cannon[cannonIdx].type) != CANNON_NAME_CULVERINE)
			{
				cannonString = cannonString + "_s";
			}
			
			cannonIcon = Cannon[cannonIdx].type$int(-1) == CANNON_NAME_CULVERINE ? "culverine" : "cannon";
			cannonCaliber = XI_ConvertString(Goods[cannonGoodIdx].Name + "_c");
			CannonTypeName = XI_ConvertString(cannonString);
		}
	}	
	
	bool spyglassMusketer = HasDescriptor(arScopeItm, "SpyGlass_Crew_1") || HasDescriptor(arScopeItm, "SpyGlass_Crew_2");
	if (spyglassMusketer && CheckCharacterPerk(chref, "MusketsShoot") && !isFort)	
	{
		sCaptainName = sCaptainName;
		sCaptainPerk = XI_ConvertString("MushketVolley");
		sBackCapTextureName = "interfaces\le\battle_interface\charbackicon2.tga";
	}
	else
	{
		sCaptainName = sCaptainName;
		sCaptainPerk = "";
        if (isFort)
        {
            sBackCapTextureName = "interfaces\le\battle_interface\charbackicon3.tga";
        }
        else
        {
			sBackCapTextureName = "interfaces\le\battle_interface\charbackicon1.tga";
		}
	}	
    //sCaptainName = XI_ConvertString("Distance") + ": " + FloatToString(Ship_GetDistance2D(GetMainCharacter(), chref), 1) + "       " + sCaptainName;
    float fDistance = float(FloatToString(Ship_GetDistance2D(GetMainCharacter(), chref), 1)); //boal
	if (panelOnly)
	{
		BI_TargetPanelData.valid = true;
		BI_TargetPanelData.isFort = isFort;
		// Basic target identity is available on the panel without a spyglass.
		BI_TargetPanelData.shipName = chref.Ship.Name$string("");
		if (isFort)
		{
			BI_TargetPanelData.shipType = XI_ConvertString("Fort_Name");
		}
		else
		{
			BI_TargetPanelData.shipType = XI_ConvertString(GetShipTypeName(chref));
		}
		BI_TargetPanelData.shipTexture = sTextureName;
		BI_TargetPanelData.uvLeft = uvLeft;
		BI_TargetPanelData.uvTop = uvTop;
		BI_TargetPanelData.uvRight = uvRight;
		BI_TargetPanelData.uvBottom = uvBottom;
		BI_TargetPanelData.hull = shipHull;
		BI_TargetPanelData.sails = shipSail;
		if (shipHull >= 0)
		{
			BI_TargetPanelData.hullMaxHP = isFort ? chref.Fort.HP$float(0.0) : float(GetCharacterShipHP(chref));
			BI_TargetPanelData.hullHP = chref.Ship.HP$float(0.0);
		}
		if (!isFort && shipSail >= 0) BI_TargetPanelData.sailPercent = GetSailPercent(chref);
		BI_TargetPanelData.crew = shipCrew;
		BI_TargetPanelData.speed = shipSpeed;
		BI_TargetPanelData.distance = fDistance;
		BI_TargetPanelData.cannons = shipCannons;
		BI_TargetPanelData.cannonCountText = "?";
		if (shipCannons >= 0) BI_TargetPanelData.cannonCountText = shipCannons + " " + DLG_DeclensionKey(shipCannons, "shipGun");
		BI_TargetPanelData.maxCannons = shipMaxCannons;
		BI_TargetPanelData.cannonType = CannonTypeName;
		BI_TargetPanelData.cannonIcon = cannonIcon;
		BI_TargetPanelData.cannonCaliber = cannonCaliber;
		BI_TargetPanelData.charge = shipCharge;
		BI_TargetPanelData.chargeName = sChargeName;
		BI_TargetPanelData.nation = shipNation;
		BI_TargetPanelData.sailState = nSailState;
		BI_TargetPanelData.shipClass = shipClass;
		BI_TargetPanelData.face = nFace;
		BI_TargetPanelData.captainName = sCaptainName;
		BI_TargetPanelData.captainBack = sBackCapTextureName;
		BI_TargetPanelData.captainPerk = sCaptainPerk;
		BI_TargetPanelData.perkKnown = spyglassMusketer && !isFort;
		BI_TargetPanelData.defence = nDefenceSkill;
		BI_TargetPanelData.cannonSkill = nCannonSkill;
		BI_TargetPanelData.navigation = nNavigationSkill;
		BI_TargetPanelData.boarding = nBoardingSkill;
		BI_TargetPanelData.surrender = bSurrender;
		BI_TargetPanelData.surrenderKnown = arScopeItm.scope.show.CheckSurrender$int(0) != 0 && !isFort;
		BI_TargetPanelData.wealth = sWealth;
		BI_TargetPanelData.wealthKnown = nWealth >= 0;
		BI_TargetPanelData.labelCrew = XI_ConvertString("Crew");
		BI_TargetPanelData.labelDistance = XI_ConvertString("Distance");
		BI_TargetPanelData.labelSpeed = XI_ConvertString("Speed");
		BI_TargetPanelData.labelCannons = XI_ConvertString("Cannons");
		BI_TargetPanelData.labelCharge = XI_ConvertString("Ammunition");
		BI_TargetPanelData.labelNavigation = XI_ConvertString("Sailing");
		BI_TargetPanelData.labelCannonSkill = XI_ConvertString("Cannons");
		BI_TargetPanelData.labelBoarding = XI_ConvertString("Grappling");
		BI_TargetPanelData.labelDefence = XI_ConvertString("CharDefence");
		BI_TargetPanelData.labelPerk = XI_ConvertString("MushketVolley");
		BI_TargetPanelData.labelCargo = XI_ConvertString("GoodsHold");
		BI_TargetPanelData.labelSurrender = XI_ConvertString("TargetPanelSurrender");
		if (BI_TargetPanelData.labelSurrender == "TargetPanelSurrender") BI_TargetPanelData.labelSurrender = "Captain surrender";
		return;
	}
	SendMessage(&objISpyGlass, "lssllsffllllllllllssslsslllls", MSG_ISG_UPDATE, shipName, shipType,  //boal
		shipHull, shipSail, shipCrew,
		shipSpeed, fDistance,
		shipCannons, shipMaxCannons, shipCharge,
		shipNation, nSailState,
		nFace, nDefenceSkill, nCannonSkill, nNavigationSkill, nBoardingSkill,
		sCaptainName, sCaptainPerk, "",
		shipClass, CannonTypeName, sChargeName, bSurrender,
		nSpec, nTrait, nWealth, sWealth);
	SendMessage(&objISpyGlass,"lsffff",MSG_ISG_SET_SHIPICON, sTextureName, uvLeft,uvTop,uvRight,uvBottom);
	uvLeft = 0;
	uvTop = 0;
	uvRight = 1.0;
	uvBottom = 1.0;
	SendMessage(&objISpyGlass,"lsffff",MSG_ISG_SET_CHARICON, sBackCapTextureName, uvLeft,uvTop,uvRight,uvBottom);
	SendMessage(&objISpyGlass,"ll",MSG_ISG_VISIBLE,true);
	// debug info -->
	if (bBettaTestMode)
	{
		ClearAllLogStrings();
		if (CheckAttribute(chref, "SeaAI.Task"))
		{
            switch (int(chref.SeaAI.Task))
            {
                case -1: sCaptainName = "AITASK_NONE"; break;
                case 0: sCaptainName = "AITASK_DRIFT";   break;
                case 1: sCaptainName = "AITASK_ATTACK";  break;
                case 2: sCaptainName = "AITASK_FOLLOW";  break;
                case 3: sCaptainName = "AITASK_DEFEND";  break;
                case 4: sCaptainName = "AITASK_DEFEND_GROUP"; break;
                case 5: sCaptainName = "AITASK_ABORDAGE"; break;
                case 6: sCaptainName = "AITASK_RUNAWAY";  break;
                case 7: sCaptainName = "AITASK_MOVE";     break;
                case 8: sCaptainName = "AITASK_BRANDER";  break;
            }
		    Log_SetStringToLog("shipType =" + GetCharacterShipType(chref) + " SeaAI.Task = " + sCaptainName);
			if (CheckAttribute(chref, "SeaAI.Task.Target"))		                               
			{
		        sCaptainName = "none";
				if (int(chref.SeaAI.Task.Target) > 0)  sCaptainName = Characters[int(chref.SeaAI.Task.Target)].id;
		        
				Log_Info("SeaAI.Task.Target = " + chref.SeaAI.Task.Target + " id npc = " + sCaptainName);
			}
            Log_Info("SeaAI.Group.Name = " + chref.SeaAI.Group.Name);
		}
		if (TestRansackCaptain && !bQuestLogShow && rand(20) == 4) // иначе не отжать кнопку
		{
		    pchar.SystemInfo.OnlyShowCharacter = true;
		    LaunchCharacter(chref);
		} 
		if (TestRansackCaptain && bQuestLogShow && rand(20) == 4) // иначе не отжать кнопку
		{
		    LaunchShipStateNPC(chref);
		} 
		Log_SetStringToLog("Cap_id = " + chref.id +" hp= " + int(chref.chr_ai.hp) + " rank= "+ chref.rank +
		                           " Moral= " + chref.ship.crew.morale);
		Log_SetStringToLog("Crew Exp = " + GetCrewExp(chref));
		Log_SetStringToLog("Ship.MaxCaliber=  " + RealShips[int(chref.Ship.Type)].MaxCaliber +
		                           " Ship.Capacity =" + GetCargoMaxSpace(chref)  +
		                           " Ship.MaxCrew= " + RealShips[int(chref.Ship.Type)].MaxCrew);

		Log_SetStringToLog("Ship.SpeedRate= " + RealShips[int(chref.Ship.Type)].SpeedRate +
		                           " Ship.TurnRate =" + RealShips[int(chref.Ship.Type)].TurnRate  +
		                           " Ship.HP=" + RealShips[int(chref.Ship.Type)].HP +
								   " Ship.SP=" + chref.ship.SP);
		Log_Info("CheckForSurrender = " + CheckForSurrender(pchar, chref, 1));
		Log_Info("CheckLockTask = " + CheckAttribute(chref, "ShipTaskLock"));
		Log_Info("CheckWatchFort = " + CheckAttribute(chref, "WatchFort"));
		if (CheckAttribute(chref, "EncType")) Log_Info("EncType = " + chref.EncType);
		if (CheckAttribute(chref, "Ship.Mode")) Log_Info("Ship.Mode = " + chref.Ship.Mode);
		if (CheckAttribute(chref, "Ship.LastBallCharacter")) Log_Info("LastBallCharacter = " + chref.Ship.LastBallCharacter);
		if (CheckAttribute(arScopeItm,"scope.show.mushketshot") && int(arScopeItm.scope.show.mushketshot) != 0  && CheckOfficersPerk(chref, "MusketsShoot")) Log_Info("MushketShot enabled");
		if (CheckAttribute(chref,"Situation")) Log_Info("Cap. Situation : " + chref.situation +" type :" + chref.situation.type);
		if (CheckAttribute(chref, "DontRansackCaptain")) Log_Info(XI_ConvertString("DontRansackCaptain"));
		if (CheckAttribute(chref, "surrendered")) Log_Info(XI_ConvertString("Surrendered"));
		if (CheckAttribute(chref, "ShipHideImmortal")) Log_Info(XI_ConvertString("ShipHideImmortal"));
		if (CheckAttribute(chref, "SeaBoss")) Log_Info(XI_ConvertString("SeaBoss")+float(chref.SeaBoss)+"");
		
//		Log_Info("ShipEnemyDisable = " + CheckAttribute(chref, "ShipEnemyDisable"));
		Log_Info("AlwaysFriend = " + CheckAttribute(chref, "AlwaysFriend"));
//		Log_Info("Coastal_Captain = " + CheckAttribute(chref, "Coastal_Captain"));
	}
	// boal <--
}

void ResetSpyGlassData()
{
	SendMessage(&objISpyGlass,"ll",MSG_ISG_VISIBLE,false);
}

void FillISpyGlassParameters()
{
	//==========================================================
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	int fTmp, fTmp2, fTmp3, fTmp4;
	int fAddX, fAddY;
	int	fOffX = 10;
	int	fOffY = 10;
	int fSizeX = 128;
	int fSizeY = 128;
	
	SetLensTexture();
	
	int nleft = int(showWindow.left);
	int ntop = int(showWindow.hudTop);
	int nright = int(showWindow.right);
	int nbottom = int(showWindow.hudBottom);

	//==========================================================
	float fRes = 0.85; // для ресайза
	objISpyGlass.shipsign.ship.texture = "interfaces\le\battle_interface\ship_icons2.tga";//
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio);
	objISpyGlass.shipsign.ship.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.shipsign.ship.uv = "0,0,0.0625,0.0625";
	objISpyGlass.shipsign.back.texture = "interfaces\le\battle_interface\shipbackicon1.tga";
	fTmp = nleft + fOffX;
	fTmp2 = ntop + fOffY;
	fTmp3 = nleft + fOffX + int(fSizeX * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fHtRatio);
	objISpyGlass.shipsign.back.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;

	// hp bar
	fRes = 0.8;
	objISpyGlass.shipsign.hp.texture = "interfaces\le\battle_interface\ShipState.tga";
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio) - int(28 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) - int(4 * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) - int(28 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int(0 * fHtRatio);
	objISpyGlass.shipsign.hp.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.shipsign.hp.uv = "0.0,0.1875,0.5,0.7968";
	// sp bar
	objISpyGlass.shipsign.sp.texture = "interfaces\le\battle_interface\ShipState.tga";
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio) + int(28 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) - int(4 * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) + int(28 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int(0 * fHtRatio);
	objISpyGlass.shipsign.sp.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.shipsign.sp.uv = "0.5,0.1875,1.0,0.7968";
	// shipclass
	objISpyGlass.shipsign.class.texture = "interfaces\le\battle_interface\ShipClass2.tga";
	fRes = 0.9;
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio);
	fTmp2 = ntop + fOffY + int(32 * fHtRatio) - int(32 * fRes * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio);
	fTmp4 = ntop + fOffY + int(32 * fRes * fHtRatio);
	objISpyGlass.shipsign.class.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	//
	fRes = 1.5;
	objISpyGlass.info.nation.texture = "interfaces\le\nations.tga";
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = nbottom + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) - int(210 * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = nbottom + fOffY + int(fSizeY * fRes * fHtRatio) - int(210 * fHtRatio);
	objISpyGlass.info.nation.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.info.nation.uv = "0,0,0.0625,1.0";

	// shipname text
	fTmp = int(150.0 * fHtRatio);
	fTmp2 = int(float(showWindow.hudTop) + 26.0 * fHtRatio);
	objISpyGlass.text.shipname.font = "interface_normal";
	objISpyGlass.text.shipname.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.shipname.color = argb(255,255,255,255);
	objISpyGlass.text.shipname.scale = 2.0 * fHtRatio;
	// shiptype text
	fTmp = int(150.0 * fHtRatio);
	fTmp2 = int(float(showWindow.hudTop) + 66.0 * fHtRatio);
	objISpyGlass.text.shiptype.font = "interface_normal";
	objISpyGlass.text.shiptype.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.shiptype.color = argb(255,255,255,255);
	objISpyGlass.text.shiptype.scale = 2.0 * fHtRatio;
	// crew text
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(64 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int(104 * fHtRatio);
	objISpyGlass.text.crew.font = "interface_normal";
	objISpyGlass.text.crew.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.crew.align = "center";
	objISpyGlass.text.crew.color = argb(255,255,255,255);
	objISpyGlass.text.crew.scale = 1.5 * fHtRatio;

	// left info icons and text
	fAddX = 120;
	fAddY = 100;
	fRes = 0.8;
	// speed icon
	objISpyGlass.info.speed.texture = "interfaces\le\battle_interface\list_icons.tga";
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int(128 * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int(128 * fHtRatio);
	objISpyGlass.info.speed.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.info.speed.uv = "0.4375,0.0,0.625,0.125";
	// speed text
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int(175 * fHtRatio);
	objISpyGlass.text.speed.font = "interface_normal";
	objISpyGlass.text.speed.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.speed.align = "left";
	objISpyGlass.text.speed.color = argb(255,255,255,255);
	objISpyGlass.text.speed.scale = 2.0 * fHtRatio;
	// sailto icon
	objISpyGlass.info.sailto.texture = "interfaces\le\battle_interface\list_icons.tga";
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*1) * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*1) * fHtRatio);
	objISpyGlass.info.sailto.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.info.sailto.uv = "0.75,0.25,0.8125,0.375";
	// sailto text
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*1) * fHtRatio);
	objISpyGlass.text.sailto.font = "interface_normal";
	objISpyGlass.text.sailto.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.sailto.align = "left";
	objISpyGlass.text.sailto.color = argb(255,255,255,255);
	objISpyGlass.text.sailto.scale = 2.0 * fHtRatio;
	// cannons icon
	objISpyGlass.info.cannon.texture = "interfaces\le\battle_interface\list_icons.tga";
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*2) * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*2) * fHtRatio);
	objISpyGlass.info.cannon.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.info.cannon.uv = "0.625,0.375,0.6875,0.5";
	// cannonstype text
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*1.85) * fHtRatio);
	objISpyGlass.text.cannonstype.font = "interface_normal";
	objISpyGlass.text.cannonstype.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.cannonstype.align = "left";
	objISpyGlass.text.cannonstype.color = argb(255,255,255,255);
	objISpyGlass.text.cannonstype.scale = 2.0 * fHtRatio;
	// cannons qty text
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*2.2) * fHtRatio);
	objISpyGlass.text.cannons.font = "interface_normal";
	objISpyGlass.text.cannons.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.cannons.align = "left";
	objISpyGlass.text.cannons.color = argb(255,255,255,255);
	objISpyGlass.text.cannons.scale = 2.0 * fHtRatio;
	// charge icon
	objISpyGlass.info.charge.texture = "interfaces\le\battle_interface\list_icons.tga";//тип боеприпасов
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*3) * fHtRatio);
	fTmp3 = nleft + fOffX + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*3) * fHtRatio);
	objISpyGlass.info.charge.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.info.charge.uv = "0.125,0.0,0.375,0.125";
	// charge text
	fTmp = nleft + fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) + int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*3) * fHtRatio);
	objISpyGlass.text.charge.font = "interface_normal";
	objISpyGlass.text.charge.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.charge.align = "left";
	objISpyGlass.text.charge.color = argb(255,255,255,255);
	objISpyGlass.text.charge.scale = 2.0 * fHtRatio;
	
	//==========================================================
	// right info icons and text
	objISpyGlass.captain.back.texture = "interfaces\le\battle_interface\shipbackicon1.tga";
	fTmp = nright - fOffX - int(fSizeX * fHtRatio);
	fTmp2 = ntop + fOffY;
	fTmp3 = nright - fOffX;
	fTmp4 = ntop + fOffY + int(fSizeY * fHtRatio);
	objISpyGlass.captain.back.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;

	fRes = 1.0;
	objISpyGlass.captain.face.texture = "interfaces\le\battle_interface\portraits\face_0.tga";
	fTmp = nright - fOffX - int(fSizeX * fRes * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int(15 * fHtRatio);
	fTmp3 = nright - fOffX - int(fSizeX * fHtRatio) + int(fSizeX * fRes * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int(15 * fHtRatio);
	objISpyGlass.captain.face.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;

	// icons
	fAddX = 120;
	fAddY = 100;
	fRes = 0.8;
	// навигация
	objISpyGlass.captain.navigation.texture = "interfaces\le\icons_spec.tga";
	fTmp = nright - fOffX - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int(128 * fHtRatio);
	fTmp3 = nright - fOffX - int(fSizeX * fHtRatio) + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int(128 * fHtRatio);
	objISpyGlass.captain.navigation.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.captain.navigation.uv = "0.5,0.125,0.625,0.25";
	// орудия
	objISpyGlass.captain.cannon.texture = "interfaces\le\icons_spec.tga";
	fTmp = nright - fOffX - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*1) * fHtRatio);
	fTmp3 = nright - fOffX - int(fSizeX * fHtRatio) + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*1) * fHtRatio);
	objISpyGlass.captain.cannon.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.captain.cannon.uv = "0.375,0.125,0.5,0.25";
	// абордаж
	objISpyGlass.captain.boarding.texture = "interfaces\le\icons_spec.tga";
	fTmp = nright - fOffX - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*2) * fHtRatio);
	fTmp3 = nright - fOffX - int(fSizeX * fHtRatio) + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*2) * fHtRatio);
	objISpyGlass.captain.boarding.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.captain.boarding.uv = "0.75,0.125,0.875,0.25";
	// защита
	objISpyGlass.captain.defence.texture = "interfaces\le\icons_spec.tga";
	fTmp = nright - fOffX - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*3) * fHtRatio);
	fTmp3 = nright - fOffX - int(fSizeX * fHtRatio) + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((128 + fAddY*3) * fHtRatio);
	objISpyGlass.captain.defence.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.captain.defence.uv = "0.875,0.125,1.0,0.25";
	// Око мертвеца
	fOffX = 45;
	fSizeX = 75;
	fRes = 1.0;
	objISpyGlass.captain.surrender.texture = "interfaces\morality.tga";
	fTmp = nright - fOffX - int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fRes * fHtRatio) + int((132 + fAddY*4) * fHtRatio);
	fTmp3 = nright - fOffX - int(fSizeX * fHtRatio) + int(fSizeX * fRes * fHtRatio) + int(0 * fHtRatio);
	fTmp4 = ntop + fOffY + int(fSizeY * fRes * fHtRatio) + int((132 + fAddY*4) * fHtRatio);
	objISpyGlass.captain.surrender.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.captain.surrender.uv = "0.5,0.0,0.65,1.0";
	fOffX = 25;

	// text
	fTmp = nright - int(150.0 * fHtRatio);
    fTmp2 = ntop + int(40.0 * fHtRatio);
	objISpyGlass.captext.capname.font = "interface_normal";
	objISpyGlass.captext.capname.pos = fTmp + "," + fTmp2;
	objISpyGlass.captext.capname.align = "right";
	objISpyGlass.captext.capname.color = argb(255,255,255,255);
	objISpyGlass.captext.capname.scale = 2.0 * fHtRatio;
	// перк
	fTmp = nright - int(150.0 * fHtRatio);
    fTmp2 = ntop + int(80.0 * fHtRatio);
	objISpyGlass.captext.capperk.font = "interface_normal";
	objISpyGlass.captext.capperk.pos = fTmp + "," + fTmp2;
	objISpyGlass.captext.capperk.align = "right";
	objISpyGlass.captext.capperk.color = argb(255,255,255,255);
	objISpyGlass.captext.capperk.scale = 2.0 * fHtRatio;
	// навигация
	fTmp = nright - fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) - int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int(175 * fHtRatio);
	objISpyGlass.captext.navigation.font = "interface_normal";
	objISpyGlass.captext.navigation.pos = fTmp + "," + fTmp2;
	objISpyGlass.captext.navigation.align = "right";
	objISpyGlass.captext.navigation.color = argb(255,255,255,255);
	objISpyGlass.captext.navigation.scale = 2.0 * fHtRatio;
	// орудия
	fTmp = nright - fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) - int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*1) * fHtRatio);
	objISpyGlass.captext.cannon.font = "interface_normal";
	objISpyGlass.captext.cannon.pos = fTmp + "," + fTmp2;
	objISpyGlass.captext.cannon.align = "right";
	objISpyGlass.captext.cannon.color = argb(255,255,255,255);
	objISpyGlass.captext.cannon.scale = 2.0 * fHtRatio;
	// абордаж
	fTmp = nright - fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) - int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*2) * fHtRatio);
	objISpyGlass.captext.boarding.font = "interface_normal";
	objISpyGlass.captext.boarding.pos = fTmp + "," + fTmp2;
	objISpyGlass.captext.boarding.align = "right";
	objISpyGlass.captext.boarding.color = argb(255,255,255,255);
	objISpyGlass.captext.boarding.scale = 2.0 * fHtRatio;
	// защита
	fTmp = nright - fOffX + int(fSizeX * fHtRatio) - int(fSizeX * fHtRatio) - int(fAddX * fHtRatio);
	fTmp2 = ntop + fOffY + int(fSizeY * fHtRatio) - int(fSizeY * fHtRatio) + int((175 + fAddY*3) * fHtRatio);
	objISpyGlass.captext.defence.font = "interface_normal";
	objISpyGlass.captext.defence.pos = fTmp + "," + fTmp2;
	objISpyGlass.captext.defence.align = "right";
	objISpyGlass.captext.defence.color = argb(255,255,255,255);
	objISpyGlass.captext.defence.scale = 2.0 * fHtRatio;
	//===============================================
	objISpyGlass.nationuvarray.uv0 = "0.0,0,0.125,1.0"; // england
	objISpyGlass.nationuvarray.uv1 = "0.125,0,0.25,1.0"; // france
	objISpyGlass.nationuvarray.uv2 = "0.25,0,0.375,1.0"; // spain
	objISpyGlass.nationuvarray.uv3 = "0.375,0,0.5,1.0"; // holland
	objISpyGlass.nationuvarray.uv4 = "0.5,0,0.625,1.0"; // pirate
	objISpyGlass.nationuvarray.uv5 = "0.5,0,0.625,1.0"; // smuggler
	//
	objISpyGlass.chargeuvarray.uv0 = "0.1875,0.0,0.25,0.125"; // balls
	objISpyGlass.chargeuvarray.uv1 = "0.25,0.0,0.3125,0.125"; // bombs
	objISpyGlass.chargeuvarray.uv2 = "0.3125,0.0,0.375,0.125"; // knippels
	objISpyGlass.chargeuvarray.uv3 = "0.125,0.0,0.1875,0.125"; // grapes
	//
	objISpyGlass.sailuvarray.uv0 = "0.5625,0.0,0.625,0.125"; // down
	objISpyGlass.sailuvarray.uv1 = "0.5,0.0,0.5625,0.125"; // middle
	objISpyGlass.sailuvarray.uv2 = "0.4375,0.0,0.5,0.125"; // up
	
	// Трейт/тип корабля оставили текстом без картинок
	// objISpyGlass.info.spec.texture = "interfaces\le\battle_interface\list_icons.tga";
	// fTmp = nleft + fOffX + int(128 * fHtRatio) - int(128 * fRes * fHtRatio) + int(fAddX * 2 * fHtRatio);
	// fTmp2 = ntop + fOffY + int(128 * fHtRatio) - int(128 * fRes * fHtRatio) + int((128 + fAddY*1) * fHtRatio);
	// fTmp3 = fTmp + int(128 * fRes * fHtRatio);
	// fTmp4 = fTmp2 + int(128 * fRes * fHtRatio);
	// objISpyGlass.info.spec.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	// objISpyGlass.info.spec.uv = "0.75,0.25,0.8125,0.375";
	
	// objISpyGlass.specuvarray.uv0 = "0.0,0,0.125,1.0";
	// objISpyGlass.specuvarray.uv1 = "0.125,0,0.25,1.0";
	// objISpyGlass.specuvarray.uv2 = "0.25,0,0.375,1.0";
	// objISpyGlass.specuvarray.uv3 = "0.375,0,0.5,1.0";
	// objISpyGlass.specuvarray.uv4 = "0.5,0,0.625,1.0";
	// objISpyGlass.specuvarray.uv5 = "0.5,0,0.625,1.0";
	
	// objISpyGlass.info.trait.texture = "interfaces\le\perks_ships.tga";
	// fTmp2 = fTmp4 + fAddY;
	// fTmp4 = fTmp2 + int(128);
	// objISpyGlass.info.trait.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	// objISpyGlass.info.trait.uv = "0.75,0.25,0.8125,0.375";
	
	// objISpyGlass.traituvarray.uv0 = "0.1875,0.0,0.25,0.125";
	// objISpyGlass.traituvarray.uv1 = "0.25,0.0,0.3125,0.125";
	// objISpyGlass.traituvarray.uv2 = "0.3125,0.0,0.375,0.125";
	// objISpyGlass.traituvarray.uv3 = "0.125,0.0,0.1875,0.125";


	fTmp = int(144.0 * fHtRatio);
	fTmp2 = int(106.0 * fHtRatio);
	fTmp3 = fTmp + int(40 * fHtRatio);
	fTmp4 = fTmp2 + int(40 * fHtRatio);
	objISpyGlass.info.wealth.texture = "interfaces\le\perks_enable.tga";
	objISpyGlass.info.wealth.pos = fTmp + "," + fTmp2 + "," + fTmp3 + "," + fTmp4;
	objISpyGlass.info.wealth.uv = "0.0,0.0,1.0,1.0";
	objISpyGlass.wealthuvarray.uv0 = "0.870,0.064,0.932,0.128";
	
	fTmp = int(200.0 * fHtRatio);
	fTmp2 = int(108.0 * fHtRatio);
	objISpyGlass.text.wealth.font = "interface_normal";
	objISpyGlass.text.wealth.pos = fTmp + "," + fTmp2;
	objISpyGlass.text.wealth.align = "left";
	objISpyGlass.text.wealth.color = argb(255,255,255,255);
	objISpyGlass.text.wealth.scale = 2.0 * fHtRatio;
}

void UpdateLensTexture()
{
	string sPath = "interfaces\le\battle_interface\spyglass\";
	string sEquipTex = sPath + pchar.equip.spyglass$string("spyglass1") + ".tga";
	string sLensTex = objISpyGlass.lens.texture$string("");
	if (sLensTex == sEquipTex)
		return;
	SetLensTexture();
	SendMessage(&objISpyGlass, "ls", MSG_ISG_SET_LENSTEX, objISpyGlass.lens.texture$string(""));
}

void SetLensTexture()
{
	string sPath = "interfaces\le\battle_interface\spyglass\";
	string sEquipTex = sPath + pchar.equip.spyglass$string("spyglass1") + ".tga";
	int nHCenter = int(showWindow.width)/2;
	int nHeight = int(showWindow.height);
	objISpyGlass.lens.texture = sEquipTex;
	// The 2:1 lens overlay covers the physical screen, independently of the HUD.
	// Its opening follows screen height, just like the shader's lens radius.
	objISpyGlass.lens.pos = GetPosString(nHCenter-nHeight-1, -1, nHCenter+nHeight, nHeight);
}

void TelescopeInitParameters(ref fTelescope)
{
	aref arItmScope;
	if( Items_FindItem(GetCharacterEquipByGroup(pchar,SPYGLASS_ITEM_TYPE),&arItmScope)>=0 )
	{	setTelescopeInitParameters(arItmScope);
	}
	else
	{
		object tmpobj;
		setTelescopeInitParameters(aref(&tmpobj));
	}
}

void setTelescopeInitParameters(aref arItmScope)
{
	string texName = "telescope.tga";
	float fZoom = 5.5;
	int activateTime = 500;
	int updateTime = 150;

	if( CheckAttribute(arItmScope,"scope.texture") )
	{	texName = arItmScope.scope.texture;
	}
	if( CheckAttribute(arItmScope,"scope.zoom") )
	{	fZoom = float(arItmScope.scope.zoom);
	}
	if( CheckAttribute(arItmScope,"scope.time_activate") )
	{	activateTime = int(arItmScope.scope.time_activate);
	}
	if( CheckAttribute(arItmScope,"scope.time_update") )
	{	updateTime = int(arItmScope.scope.time_update);
	}

	SendMessage(&objISpyGlass, "lsfll", MSG_TELESCOPE_SET_TYPE, texName, fZoom, activateTime, updateTime);
}
