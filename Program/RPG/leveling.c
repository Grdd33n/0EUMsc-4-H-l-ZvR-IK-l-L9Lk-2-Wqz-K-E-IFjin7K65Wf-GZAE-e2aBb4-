// порог ранга
int GetCharacterRankRate(ref _refCharacter)
{
    return CheckCharacterPerk(_refCharacter, "SharedExperience") ? 38 : 39;
}

int GetCharacterRankRateCur(ref _refCharacter)
{
    if(!CheckAttribute(_refCharacter, "rank_exp"))
	{
		_refCharacter.rank_exp = 0;
	}
    return int(_refCharacter.rank_exp);
}

// сброс всех порогов (буфер расчета, пересчитывается от вещей +1)
void ClearCharacterExpRate(ref _chref)
{
    int    i;
    string name;

    for (i=1; i <= SKILL_QTY; i++)
    {
        name = GetSkillNameByIdx(i);
        DeleteAttribute(_chref, "skill." + name + "_rate");
    }
}

// когда меняется порог кача, нужно сбросить очки, иначе будет по 120%
void RefreshCharacterSkillExpRate(ref _chref)
{
    int    i;
    string name;

    // --> Оптимизация для интерфейсов. Тут цикл, где на каждом шагу:
    // Посмотреть порог -> посмотреть спешиал -> проверить пенальти -> посмотреть Навигацию 
    AddCharacterExpToSkill(_chref, SKILL_SAILING, 0.0);
    ApplayNewSkill(_chref, SKILL_SAILING, 0);
    _chref.TempSailing = GetSkillWithOfficer(_chref, SKILL_SAILING); // бэкапим её
    // <-- Оптимизация (and its really works!)

    for (i=1; i <= SKILL_QTY; i++)
    {
        name = GetSkillNameByIdx(i);
        if (name == SKILL_SAILING) continue; // SKILL_SAILING
        AddCharacterExpToSkill(_chref, name, 0.0);
        ApplayNewSkill(_chref, name, 0); // иначе перки  будут 23/22
    }

    DeleteAttribute(_chref, "TempSailing"); // убираем бэкап
}

void AddCharacterExpToSkillSquadron(ref _refCharacter, string _skill, float _addValue)
{
    int cn,i;
	ref chref;

	for(i=0; i<4; i++)
	{
		cn = GetCompanionIndex(_refCharacter,i);
		if(cn!=-1)
		{    // и квестовым тоже
			AddCharacterExpToSkill(GetCharacter(cn), _skill, _addValue);
		}
	}
}

// Опыт от действий ГГ до личных модификаторов получателя; потолка в 100% опыта ГГ нет.
float LVL_CalcInheritedSkillExp(float captainExp, float share, bool hasKlevret)
{
	float bonus = hasKlevret ? LVL_KLEVRET_SHARED_EXP_BONUS : 0.0;
	return captainExp * share * (1.0 + bonus);
}

void AddCharacterExpToSkill(ref _chref, string _skill, float _addValue)
// _chref - character _skill - name ex -"Fencing"  _skill_exp = "Fencing_exp"   _addValue = 100
{
	if (CheckAttribute(pchar, "GenQuest.NoExp")) return;
    string  _skill_exp = _skill + "_exp";
    if (!CheckAttribute(_chref, "skill." + _skill_exp))
    {
        _chref.skill.(_skill_exp) = 0;
    }

    // boal 300804 падение экспы
    if (_addValue < 0)
    {
        _chref.skill.(_skill_exp) = int(_chref.skill.(_skill_exp)) + _addValue;
        if (int(_chref.skill.(_skill_exp)) < 0)
        {
            _chref.skill.(_skill_exp) = 0;
        }
        return;
    }

    if(_addValue > 0)
    {
        float mtp = 1.0;
        mtp += GetAttributeFloat(_chref, "ct." + CT_EQUIP + "." + M_EXP_RATE);
        mtp += GetAttributeFloat(_chref, "ct." + CT_EQUIP + "." + _skill + "_" + M_EXP_RATE);
        _addValue *= mtp;
    }
    // Лог
    if (bExpLogShow && IsOfficer(_chref))
    {
        Log_Info(_chref.id + " take " + FloatToString(_addValue, 2) + " exp to " + _skill);
    }

    if (CheckAttribute(_chref, "skill." + _skill) && int(_chref.skill.(_skill)) < SKILL_MAX)// && int(_chref.skill.(_skill)) > 0)
    { // if skill = 0 then it is great loser
        _chref.skill.(_skill_exp) = float(_chref.skill.(_skill_exp)) + _addValue;
        float fExpRate = GetCharacterExpRate(_chref, _skill);
        object progress;
        bool playerProgress = int(_chref.index) == GetMainCharacterIndex();
        bool progressCaptured = false;
        while ( int(int(_chref.skill.(_skill)) * fExpRate) <= float(_chref.skill.(_skill_exp)) && int(_chref.skill.(_skill)) < SKILL_MAX )
        {
            if (playerProgress && !progressCaptured)
            {
                LVL_CaptureProgression(_chref, &progress);
                progressCaptured = true;
            }
            _chref.skill.(_skill_exp) = float(_chref.skill.(_skill_exp)) - int(int(_chref.skill.(_skill)) * fExpRate);
            AddCharacterSkillDontClearExp(_chref, _skill, 1, playerProgress);
            fExpRate = GetCharacterExpRate(_chref, _skill); // Обновим на случай повышения fRateReg
            // оптимизация скилов
            DeleteAttribute(_chref, "BakSkill." + _skill);
            DeleteAttribute(_chref, "BakSkillCount." + _skill);
        }
        if (progressCaptured) LVL_ShowProgression(_chref, &progress);
    }

    // Officers
    if (_addValue > 0 && int(_chref.index) == GetMainCharacterIndex()) // Только для ГГ
    {
        if(ShowExpNotifications()) notification(StringFromKey("RPGUtilite_1"), _skill);

        float div;
        ref recipient;
        float leadershipFactor = 1 + LVL_GetCurrentLeadershipBonusMtp();
		int cn, i, iPas;
		iPas = GetPassengersQuantity(_chref);
        for(i=0; i<iPas; i++)
        {
            cn = GetPassenger(_chref,i);
            if(cn!=-1)
            {
               if (isOfficerInShip(GetCharacter(cn), true))
               {
                    div = 0.65 * leadershipFactor;
               }
               else
               {
                    div = 0.25;
               }
               recipient = GetCharacter(cn);
               AddCharacterExpToSkill(recipient, _skill, LVL_CalcInheritedSkillExp(_addValue, div, IsEquipCharacterByArtefact(recipient, "totem_04")));
            }
        }
        for(i=1; i<COMPANION_MAX; i++)
        {
            cn = GetCompanionIndex(_chref,i);
            if(cn!=-1)
            {
               div = 0.4 * leadershipFactor;
               recipient = GetCharacter(cn);
               AddCharacterExpToSkill(recipient, _skill, LVL_CalcInheritedSkillExp(_addValue, div, IsEquipCharacterByArtefact(recipient, "totem_04")));
            }
        }
    }
}

// Текущий бонус лидерства к содержанию офицеров и набора опыта
float LVL_GetCurrentLeadershipBonusMtp(string _temp = "")
{
	if (bMainMenu) return GetPiratesMtp(LVL_MAX_LEADERSHIP_BONUS_MTP, PIRATES_A, 2.5, &NullCharacter);
	return GetPiratesMtp(LVL_MAX_LEADERSHIP_BONUS_MTP, PIRATES_A, 2.5);
}

// Максимальный бонус лидерства к содержанию офицеров и набора опыта, метод нужен для локализации
float LVL_GetMAXLeadershipBonusMtp(string _temp = "")
{
	return LVL_MAX_LEADERSHIP_BONUS_MTP;
}

int AddCharacterExp(ref _refCharacter,int _exp)
{
	int retVal = false;
	return retVal;
}

int CalculateExperienceFromRank(int _Rank)
{
	if(_Rank<2) return 0;
	int retVal = 100;
	return retVal;
}
// личные перки
int GetFreePoints_SelfRate(ref _chref)
{
    return GetIntByCondition(CheckCharacterPerk(_chref, "SharedExperience"), 11, 10);
}

// корабельные перки 
int GetFreePoints_ShipRate(ref _chref)
{
    return GetIntByCondition(CheckCharacterPerk(_chref, "SharedExperience"), 18, 16);
}

#define LVL_PROGRESSION_EXP_FAST   55.0
#define LVL_PROGRESSION_EXP_NORMAL 65.0
#define LVL_PROGRESSION_EXP_SLOW   95.0

float GetProgressionExpBase()
{
	switch (iProgressionSpeed)
	{
		case PROGRESSION_FAST: return LVL_PROGRESSION_EXP_FAST;
		case PROGRESSION_SLOW: return LVL_PROGRESSION_EXP_SLOW;
	}
	return LVL_PROGRESSION_EXP_NORMAL;
}

// Порог следующего умения. applyProgression=false сохраняет исходный расчёт стартовых умений.
float GetCharacterExpRate(ref _chref, string _skill, bool applyProgression = true)
{
    string  skill_rate = _skill + "_rate";

    if (!CheckAttribute(_chref, "skill." + skill_rate))
    {
        float  divBy = 1.0;
		float  fRateReg = 0.60;

		divBy = float(GetPiratesImpactOnSkill(_chref, _skill)) * 0.1;
		
		int Skill_Val = GetSkillValue(_chref, SKILL_TYPE, _skill);
        if(Skill_Val > 15 && Skill_Val < 26) fRateReg = 0.75;
        else if(Skill_Val > 25 && Skill_Val < 36) fRateReg = 0.85;
        else if(Skill_Val > 35 && Skill_Val < 51) fRateReg = 1.00;
        else if(Skill_Val > 50 && Skill_Val < 66) fRateReg = 1.43;
        else if(Skill_Val > 65 && Skill_Val < 76) fRateReg = 1.75;
        else if(Skill_Val > 75 && Skill_Val < 86) fRateReg = 1.97;
        else if(Skill_Val > 85 && Skill_Val < 95) fRateReg = 2.31;
        else if(Skill_Val > 94 && Skill_Val < 99) fRateReg = 2.64;
        else if(Skill_Val > 98) fRateReg = 10.00;
		
        _chref.skill.(skill_rate) = float(MOD_EXP_RATE / divBy)*fRateReg;
    }
    if (applyProgression) return float(_chref.skill.(skill_rate)) * GetProgressionExpBase() / MOD_EXP_RATE;
    return float(_chref.skill.(skill_rate));
}


void LVL_CaptureProgression(ref chr, ref progress)
{
    progress.rank = int(chr.rank);
    progress.health = LAi_GetCharacterMaxHP(chr);
    progress.energy = LAi_GetCharacterMaxEnergy(chr);
    progress.personal = GetFreePerkPoints(chr, "self");
    progress.ship = GetFreePerkPoints(chr, "ship");
}

void LVL_ShowProgression(ref chr, ref progress)
{
    int personalPoints = GetFreePerkPoints(chr, "self") - int(progress.personal);
    int shipPoints = GetFreePerkPoints(chr, "ship") - int(progress.ship);
    int rank = int(chr.rank);
    if (rank > int(progress.rank))
    {
        float health = LAi_GetCharacterMaxHP(chr) - float(progress.health);
        float energy = LAi_GetCharacterMaxEnergy(chr) - float(progress.energy);
        Announcement_LevelUp(rank, health, energy, personalPoints, shipPoints);
        return;
    }
    if (personalPoints > 0 || shipPoints > 0)
        Announcement_AbilityPoints(rank, personalPoints, shipPoints);
}

void ApplayNewSkill(ref _chref, string _skill, int _addValue, bool deferProgression = false)
{
    object progress;
    bool showProgression = !deferProgression && int(_chref.index) == GetMainCharacterIndex();
    if (showProgression) LVL_CaptureProgression(_chref, &progress);

    // трем кэш
    DeleteAttribute(_chref, "BakSkill." + _skill);
	// boal 05.05.04 разделение по группам -->
    if (isSelfTypeSkill(_skill))
    {
        if(CheckAttribute(_chref,"perks.FreePoints_self_exp"))
        {
            _chref.perks.FreePoints_self_exp = int(_chref.perks.FreePoints_self_exp) + _addValue;
        }
        else
        {	_chref.perks.FreePoints_self_exp = _addValue;
        }
        if (int(_chref.perks.FreePoints_self_exp) >= GetFreePoints_SelfRate(_chref))
        {
            DeleteAttribute(&InterfaceStates, "markers." + _chref.id);
            _chref.perks.FreePoints_self_exp = 0;
            if(CheckAttribute(_chref,"perks.FreePoints_self"))
            {
                _chref.perks.FreePoints_self = int(_chref.perks.FreePoints_self) + 1;
            }
            else
            {	_chref.perks.FreePoints_self = 1;
            }
            if (int(_chref.index) == GetMainCharacterIndex())
            {
			    if(CheckAttribute(_chref,"systeminfo.tutorial.Perk"))
			    {
				    Tutorial_Perk("");
				    DeleteAttribute(_chref,"systeminfo.tutorial.Perk");
			    }
				if(GetMaxAutoSaves("Perk") != 0)
				{
					DeleteAfterSaveFunction();
					PostEvent("Event_NewAutoSave", 1, "s", "Perk");
				}
            }
        }
    }
    else
    {
        if(CheckAttribute(_chref,"perks.FreePoints_ship_exp"))
        {
            _chref.perks.FreePoints_ship_exp = int(_chref.perks.FreePoints_ship_exp) + _addValue;
        }
        else
        {	_chref.perks.FreePoints_ship_exp = _addValue;
        }
        if (int(_chref.perks.FreePoints_ship_exp) >= GetFreePoints_ShipRate(_chref))
        {
            DeleteAttribute(&InterfaceStates, "markers." + _chref.id);
            _chref.perks.FreePoints_ship_exp = 0;
            if(CheckAttribute(_chref,"perks.FreePoints_ship"))
            {
                _chref.perks.FreePoints_ship = int(_chref.perks.FreePoints_ship) + 1;
            }
            else
            {	_chref.perks.FreePoints_ship = 1;
            }
            if (int(_chref.index) == GetMainCharacterIndex())
            {
			    if(CheckAttribute(_chref,"systeminfo.tutorial.Perk"))
			    {
				    Tutorial_Perk("");
				    DeleteAttribute(_chref,"systeminfo.tutorial.Perk");
			    }
				if(GetMaxAutoSaves("Perk") != 0)
				{
					DeleteAfterSaveFunction();
					PostEvent("Event_NewAutoSave", 1, "s", "Perk");
				}
            }
        }
    }
    // boal 05.05.04 разделение по группам <--


    if(!CheckAttribute(_chref, "rank_exp"))
    {
        _chref.rank_exp = 0;
    }
    _chref.rank_exp = int(_chref.rank_exp) + _addValue;

    if (int(_chref.rank_exp) >= GetCharacterRankRate(_chref)) // use classic mode - 2 skill = 1 rank
    {
        _chref.rank_exp = 0;
       _chref.rank = int(_chref.rank) + 1;
        if (HasTrait(_chref, FEAT_BOOKWORM))
        {
            AddToAttributeInt(_chref, "perks.FreePoints_ship", 1);
            AddToAttributeInt(_chref, "perks.FreePoints_self", 1);
        }
        else if (CheckAttribute(_chref, "Payment") && HasHobby(pchar, FEAT_CHESS))
        {
            AddToAttributeInt(_chref, "perks.FreePoints_ship", 1);
            AddToAttributeInt(_chref, "perks.FreePoints_self", 1);
        }

        float mhp = LAi_GetCharacterMaxHP(_chref);
        CT_UpdateCashTables(_chref);
        LAi_SetHP(_chref,mhp,mhp);
        SetEnergyToCharacter(_chref);

        // if (CheckCharacterPerk(_chref, "EnergyPlus"))
		// {
		//     if (!CheckAttribute(_chref, "PerkValue.EnergyPlus"))
		// 	{
		//   		_chref.PerkValue.EnergyPlus = 0;
		// 	}
		// 	// belamour legendary edition новый бонус к энергии 
		// 	_chref.PerkValue.EnergyPlus = int(_chref.rank);
		// 	SetEnergyToCharacter(_chref);
		// }

        // сообщение в лог
        //if(IsOfficer(_chref) || IsCompanion(_chref))

		if(int(_chref.index) == GetMainCharacterIndex())
        {
            Event("PlayerLevelUp");
			if(GetMaxAutoSaves("Rank") != 0)
			{
				DeleteAfterSaveFunction();
				PostEvent("Event_NewAutoSave", 1, "s", "Rank");
			}
            //QuestsCheck();
        }
    }

    if (_addValue > 0 ) Event(EVENT_CT_UPDATE_FELLOW, "a", _chref);
    if (showProgression) LVL_ShowProgression(_chref, &progress);
}


int AddCharacterSkill(ref _chref, string _skill, int _addValue)
{
    string  _skill_exp = _skill + "_exp";

    if (_addValue > 0)
	{
	    if ((int(_chref.skill.(_skill)) + _addValue) > SKILL_MAX)
	    {
	        _addValue = SKILL_MAX - int(_chref.skill.(_skill));
	    }
	}
    _chref.skill.(_skill) = int(_chref.skill.(_skill)) + _addValue;

	if (int(_chref.skill.(_skill)) < 1)
	{
        _chref.skill.(_skill) = 1;
	}
	if (int(_chref.skill.(_skill)) > SKILL_MAX )
	{
	    _chref.skill.(_skill) = SKILL_MAX;
	}
	_chref.skill.(_skill_exp) = 0;
	if (_addValue >= 0)
	{
	   ApplayNewSkill(_chref, _skill, _addValue);
	}
    else if (_addValue < 0 ) Event(EVENT_CT_UPDATE_FELLOW, "a", _chref);

	return int(_chref.skill.(_skill));
}

void AddCharacterSkillDontClearExp(ref _chref, string _skill, int _addValue, bool deferProgression = false)
{
    /*if (_addValue > 0)
	{
	    if ((int(_chref.skill.(_skill)) + _addValue) > SKILL_MAX)
	    {
	        _addValue = SKILL_MAX - int(_chref.skill.(_skill));
	    }
	} */
	_chref.skill.(_skill) = int(_chref.skill.(_skill)) + _addValue;

	if (int(_chref.skill.(_skill)) < 1)
	{
        _chref.skill.(_skill) = 1;
	}
	if (int(_chref.skill.(_skill)) > SKILL_MAX )
	{
	    _chref.skill.(_skill) = SKILL_MAX;
	}
	if (_addValue >= 0)
	{
	   ApplayNewSkill(_chref, _skill, _addValue, deferProgression);
	}
}


float GetSkillValueExp(ref _refCharacter, string _skillName)
{
    string skillName_exp = _skillName + "_exp";
    if (!CheckAttribute(_refCharacter, "Skill."+skillName_exp))
	{
		_refCharacter.Skill.(skillName_exp) = 0;
	}
    return float(_refCharacter.Skill.(skillName_exp));
}

void AddCharacterSkillPoints(ref _chref, string _skill, int _addValue)
{
	_chref.skill.(_skill) = int(_chref.skill.(_skill)) + _addValue;

	if (int(_chref.skill.(_skill)) < 1)
	{
        _chref.skill.(_skill) = 1;
	}
	if (int(_chref.skill.(_skill)) > SKILL_MAX )
	{
	    _chref.skill.(_skill) = SKILL_MAX;
	}
	if (_addValue >= 0)
	{
	   ApplayNewSkill(_chref, _skill, _addValue);
	   notification(XI_ConvertString(_skill) + " + " + _addValue, _skill);
	}
}

#define SKILL_GROWTH_LEADERSHIP_LEADERSHIP 0.80
#define SKILL_GROWTH_LEADERSHIP_TALENT 0.20
#define SKILL_GROWTH_FENCINGL_REACTION 0.70
#define SKILL_GROWTH_FENCINGL_PERCEPTION 0.30
#define SKILL_GROWTH_FENCINGS_STRENGTH 0.50
#define SKILL_GROWTH_FENCINGS_ENDURANCE 0.50
#define SKILL_GROWTH_FENCINGH_ENDURANCE 0.55
#define SKILL_GROWTH_FENCINGH_STRENGTH 0.45
#define SKILL_GROWTH_PISTOL_PERCEPTION 0.80
#define SKILL_GROWTH_PISTOL_REACTION 0.20
#define SKILL_GROWTH_SNEAK_TALENT 0.70
#define SKILL_GROWTH_SNEAK_LEADERSHIP 0.30

#define SKILL_GROWTH_SAILING_REACTION 0.55
#define SKILL_GROWTH_SAILING_TALENT 0.45
#define SKILL_GROWTH_CANNONS_PERCEPTION 0.70
#define SKILL_GROWTH_CANNONS_STRENGTH 0.30
#define SKILL_GROWTH_GRAPPLING_REACTION 0.60
#define SKILL_GROWTH_GRAPPLING_LEADERSHIP 0.40
#define SKILL_GROWTH_DEFENCE_LEADERSHIP 0.50
#define SKILL_GROWTH_DEFENCE_ENDURANCE 0.50
#define SKILL_GROWTH_REPAIR_STRENGTH 0.70
#define SKILL_GROWTH_REPAIR_ENDURANCE 0.30
#define SKILL_GROWTH_COMMERCE_TALENT 0.70
#define SKILL_GROWTH_COMMERCE_PERCEPTION 0.30

string GetSkillGrowthInfluenceText(float weight)
{
	if (weight >= 0.60) return DLG_Convert("SkillTooltipStrongInfluence", "RPGDescribe.txt");
	if (weight >= 0.55) return DLG_Convert("SkillTooltipNoticeableInfluence", "RPGDescribe.txt");
	if (weight < 0.40) return DLG_Convert("SkillTooltipWeakInfluence", "RPGDescribe.txt");
	if (weight == 0.50) return DLG_Convert("SkillTooltipEqualInfluence", "RPGDescribe.txt");
	return DLG_Convert("SkillTooltipModerateInfluence", "RPGDescribe.txt");
}

// Взвешенная базовая характеристика в шкале от 10 до 100.
float GetPiratesImpactOnSkill(ref chr, string skillName)
{
	switch (skillName)
	{
		case SKILL_LEADERSHIP: return GetPiratesBase(chr, PIRATES_A) * (SKILL_GROWTH_LEADERSHIP_LEADERSHIP * 10.0) + GetPiratesBase(chr, PIRATES_T) * (SKILL_GROWTH_LEADERSHIP_TALENT * 10.0);
		case SKILL_F_LIGHT:    return GetPiratesBase(chr, PIRATES_R) * (SKILL_GROWTH_FENCINGL_REACTION * 10.0) + GetPiratesBase(chr, PIRATES_I) * (SKILL_GROWTH_FENCINGL_PERCEPTION * 10.0);
		case SKILL_FENCING:    return GetPiratesBase(chr, PIRATES_P) * (SKILL_GROWTH_FENCINGS_STRENGTH * 10.0) + GetPiratesBase(chr, PIRATES_E) * (SKILL_GROWTH_FENCINGS_ENDURANCE * 10.0);
		case SKILL_F_HEAVY:    return GetPiratesBase(chr, PIRATES_E) * (SKILL_GROWTH_FENCINGH_ENDURANCE * 10.0) + GetPiratesBase(chr, PIRATES_P) * (SKILL_GROWTH_FENCINGH_STRENGTH * 10.0);
		case SKILL_PISTOL:     return GetPiratesBase(chr, PIRATES_I) * (SKILL_GROWTH_PISTOL_PERCEPTION * 10.0) + GetPiratesBase(chr, PIRATES_R) * (SKILL_GROWTH_PISTOL_REACTION * 10.0);
		case SKILL_SNEAK:      return GetPiratesBase(chr, PIRATES_T) * (SKILL_GROWTH_SNEAK_TALENT * 10.0) + GetPiratesBase(chr, PIRATES_A) * (SKILL_GROWTH_SNEAK_LEADERSHIP * 10.0);

		case SKILL_SAILING:    return GetPiratesBase(chr, PIRATES_R) * (SKILL_GROWTH_SAILING_REACTION * 10.0) + GetPiratesBase(chr, PIRATES_T) * (SKILL_GROWTH_SAILING_TALENT * 10.0);
		case SKILL_CANNONS:    return GetPiratesBase(chr, PIRATES_I) * (SKILL_GROWTH_CANNONS_PERCEPTION * 10.0) + GetPiratesBase(chr, PIRATES_P) * (SKILL_GROWTH_CANNONS_STRENGTH * 10.0);
		case SKILL_GRAPPLING:  return GetPiratesBase(chr, PIRATES_R) * (SKILL_GROWTH_GRAPPLING_REACTION * 10.0) + GetPiratesBase(chr, PIRATES_A) * (SKILL_GROWTH_GRAPPLING_LEADERSHIP * 10.0);
		case SKILL_DEFENCE:    return GetPiratesBase(chr, PIRATES_A) * (SKILL_GROWTH_DEFENCE_LEADERSHIP * 10.0) + GetPiratesBase(chr, PIRATES_E) * (SKILL_GROWTH_DEFENCE_ENDURANCE * 10.0);
		case SKILL_REPAIR:     return GetPiratesBase(chr, PIRATES_P) * (SKILL_GROWTH_REPAIR_STRENGTH * 10.0) + GetPiratesBase(chr, PIRATES_E) * (SKILL_GROWTH_REPAIR_ENDURANCE * 10.0);
		case SKILL_COMMERCE:   return GetPiratesBase(chr, PIRATES_T) * (SKILL_GROWTH_COMMERCE_TALENT * 10.0) + GetPiratesBase(chr, PIRATES_I) * (SKILL_GROWTH_COMMERCE_PERCEPTION * 10.0);
	}
}