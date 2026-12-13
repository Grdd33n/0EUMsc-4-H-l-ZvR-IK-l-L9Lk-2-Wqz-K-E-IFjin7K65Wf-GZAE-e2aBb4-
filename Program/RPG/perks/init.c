#include "characters\RPG\perks\init\self.c"
#include "characters\RPG\perks\init\ship.c"

void extrnInitPerks()
{
	DeleteAttribute(&ChrPerksList, "list");
	// NPCOnly - только НПС  PlayerOnly - только ГГ, Hidden - скрыт для всех, кодерские трюки Боссов-НПС
	// navigator  boatswain  cannoner doctor carpenter treasurer fighter  - офицеры  для  .OfficerType
	// belamour Перки индивидуализации по хиротайпам HT1,HT2,HT3,HT4 для legendary edition (бутафория)
	// Гимнаст(HT1), Счетовод(HT2), Атлет(HT3), Стрелок(HT4)

	// список из ВМЛ -->
	//	Personal Skills Group
	//==========================================================
	aref list;
	makearef(list, ChrPerksList.list);
	initSelfPerks(&list);
	initShipPerks(&list);
	InitBackStoryPerks(&list);

	/////////////////////////////////////////////////////////////
	/// Скрытые перки
	/////////////////////////////////////////////////////////////

	// скрытый перк даёт 1.5 к приросту энергии, даётся ГГ и боссам уровней
	ChrPerksList.list.Energaiser.descr = "perkEnergaiser";
	ChrPerksList.list.Energaiser.Hidden = true;
	ChrPerksList.list.Energaiser.cost = 0;
	ChrPerksList.list.Energaiser.BaseType = "Utility";

	// скрытый перк даёт бонус в 5% к базовой скорости корабля при наличии всех карт
	ChrPerksList.list.MapMaker.descr = "perkMapMaker";
	ChrPerksList.list.MapMaker.PlayerOnly = true;
	ChrPerksList.list.MapMaker.Hidden = true;
	ChrPerksList.list.MapMaker.cost = 0;
	ChrPerksList.list.MapMaker.BaseType = "Utility";

	ChrPerksList.list.Rush.descr = "perkRush";
	ChrPerksList.list.Rush.TimeDelay = 72; // 12+60
	ChrPerksList.list.Rush.TimeDuration = 12;
	ChrPerksList.list.Rush.Hidden = true;
	ChrPerksList.list.Rush.cost = 0;
	ChrPerksList.list.Rush.BaseType = "Utility";

	// Личные спецперки при выборе ГГ
	// JOKERTODO найти проверки заменить
	// ChrPerksList.list.HT1.descr = "perkHT1";
	// ChrPerksList.list.HT1.PlayerOnly = true;
	// ChrPerksList.list.HT1.Hidden = true;
	// ChrPerksList.list.HT1.cost = 0;
	// ChrPerksList.list.HT1.BaseType = "Utility";

	// ChrPerksList.list.HT2.descr = "perkHT2";
	// ChrPerksList.list.HT2.PlayerOnly = true;
	// ChrPerksList.list.HT2.Hidden = true;
	// ChrPerksList.list.HT2.cost = 0;
	// ChrPerksList.list.HT2.BaseType = "Utility";

	// ChrPerksList.list.HT3.descr = "perkHT3";
	// ChrPerksList.list.HT3.PlayerOnly = true;
	// ChrPerksList.list.HT3.Hidden = true;
	// ChrPerksList.list.HT3.cost = 0;
	// ChrPerksList.list.HT3.BaseType = "Utility";

	// ChrPerksList.list.HT4.descr = "perkHT4";
	// ChrPerksList.list.HT4.PlayerOnly = true;
	// ChrPerksList.list.HT4.Hidden = true;
	// ChrPerksList.list.HT4.cost = 0;
	// ChrPerksList.list.HT4.BaseType = "Utility";
}

void InitBackStoryPerks(ref perks)
{
	aref perk;

	// Дуэлянт
	perk = InitBackstoryPerk(perks, "TannedLeather", "HT1", "self");
	AddCallback(&perk, CT_EQUIP, "Perk_TannedLeather");
	SetAttribute(perk,"descriptors."+M_ARMOR_TYPE + "_" + ARMOR_LIGHT, true);
	InitBackstoryPerk(perks, "DeathWalz", "HT1", "self");
	perk = InitBackstoryPerk(perks, "AbordageTraining", "HT1", "ship");
	perk.OfficerType = JOB_BOATSWAIN;
	SetAttribute(perk, "descriptors." + perk.OfficerType, true);

	// Счетовод
	InitBackstoryPerk(perks, "GoodTalker", "HT2", "self");
	InitBackstoryPerk(perks, "Businessman", "HT2", "self");
	perk = InitBackstoryPerk(perks, "RatsWolf", "HT2", "ship");
	perk.OfficerType = JOB_TREASURER;
	SetAttribute(perk, "descriptors." + perk.OfficerType, true);

	// Атлет
	perk = InitBackstoryPerk(perks, "Mule", "HT3", "self");
	SetAttribute(perk, "descriptors."+M_WEAPON_TYPE + "_" + WEAPON_HEAVY, true);
	SetAttribute(perk, "descriptors."+M_ARMOR_TYPE + "_" + WEAPON_MEDIUM, true);
	SetAttribute(perk, "descriptors."+M_ARMOR_TYPE + "_" + ARMOR_HEAVY, true);
	SetAttribute(perk, "descriptors."+M_ARMOR_TYPE + "_" + ARMOR_MEDIUM, true);
	SetModifier(&perk, M_WEIGHT_PER_RANK, PERK_VALUE_MULE);
	AddCallback(&perk, CT_EQUIP, "Perk_Mule");
	perk = InitBackstoryPerk(perks, "SwordArt", "HT3", "self");
	AddCallback(&perk, CT_EQUIP, "Perk_SwordArt");
	SetAttribute(perk, "descriptors."+M_WEAPON_TYPE + "_" + WEAPON_HEAVY, true);
	SetAttribute(perk, "descriptors."+M_WEAPON_TYPE + "_" + WEAPON_LIGHT, true);
	SetAttribute(perk, "descriptors."+M_WEAPON_TYPE + "_" + WEAPON_MEDIUM, true);
	perk = InitBackstoryPerk(perks, "DieHard", "HT3", "ship");
	perk.OfficerType = JOB_DOCTOR;
	SetAttribute(perk, "descriptors." + perk.OfficerType, true);

	// Стрелок
	perk = InitBackstoryPerk(perks, "Sniper", "HT4", "self");
	SetAttribute(perk,"descriptors.OneHanded", true);	
	SetAttribute(perk,"descriptors.TwoHanded", true);
	perk = InitBackstoryPerk(perks, "Karoliner", "HT4", "self");
	SetAttribute(perk,"descriptors.OneHanded", true);	
	SetAttribute(perk,"descriptors.TwoHanded", true);
	AddCallback(&perk, CT_EQUIP, "Perk_Karoliner");
	perk = InitBackstoryPerk(perks, "Bombardier", "HT4", "ship");
	perk.officerType = JOB_CANNONER;
	SetAttribute(perk, "descriptors." + perk.OfficerType, true);

	// Командир
	InitBackstoryPerk(perks, "ControlFreak", "HT5", "self");
	perk = InitBackstoryPerk(perks, "DoubleBottom", "HT5", "self");
	AddCallback(&perk, CT_EQUIP, "Perk_DoubleBottom");
	perk = InitBackstoryPerk(perks, "Trainer", "HT5", "ship");
	perk.OfficerType = JOB_BOATSWAIN;
	SetAttribute(perk, "descriptors." + perk.OfficerType, true);

	// Проныра
	InitBackstoryPerk(perks, "TreasureHunter", "HT6", "self");
	perk = InitBackstoryPerk(perks, "Opportunist", "HT6", "self");
	AddCallback(&perk, CT_EQUIP, "Perk_Opportunist");
	perk = InitBackstoryPerk(perks, "Rewrite", "HT6", "ship");
	perk.OfficerType = JOB_TREASURER;
	SetAttribute(perk, "descriptors." + perk.OfficerType, true);
}

aref InitBackstoryPerk(ref perks, string perkName, string HeroType, string type)
{
	ChrPerksList.backstory.(HeroType).(perkName) = 1;

	aref perk = touchattr(perks.(perkName));
	perk.PlayerOnly = true;
	perk.HeroType = HeroType;
	perk.cost = -1;
	perk.BaseType = type;
	return perk;
}