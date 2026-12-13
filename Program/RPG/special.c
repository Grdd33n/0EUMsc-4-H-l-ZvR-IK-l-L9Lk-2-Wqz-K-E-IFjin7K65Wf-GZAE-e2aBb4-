
// Получить базовый уровень характеристики без бонусов
int GetPiratesBase(ref chr, string piratesName)
{
	return GetAttributeInt(chr, PIRATES_TYPE + "." + piratesName);
}

// Получить уровень характеристики со всеми эффектами и штрафом от навигации
int GetPirates(ref chr, string piratesName)
{
	int value = GetPiratesIgnoreNavy(chr, piratesName);
	value -= GetAttributeInt(chr, "ct.com.navyPenaltySpecial");
	return iClamp(1, PIRATES_MAX, value);
}

// Получить уровень характеристики со всеми эффектами, но без штрафа от навигации
int GetPiratesIgnoreNavy(ref chr, string piratesName)
{
	if (!LAi_IsArmed(chr)) return GetPiratesBase(chr, piratesName);

	if (!CheckAttribute(chr, "ct." + CT_COMMON + "." + PIRATES_TYPE + piratesName)) CT_UpdateCommonTable(chr);
	int value = CT_GetInt(chr, CT_COMMON, PIRATES_TYPE + piratesName);
	return iClamp(1, PIRATES_MAX, value);
}

int AddPIRATES(ref _refCharacter, string _skillName, int _add)
{
    string _type = PIRATES_TYPE;
    
    if (CheckAttribute(_refCharacter, _type + "." + _skillName))
    {
        _refCharacter.(_type).(_skillName) = int(_refCharacter.(_type).(_skillName)) + _add;
    }
    else
    {
        _refCharacter.(_type).(_skillName) = _add;
    }
    if (int(_refCharacter.(_type).(_skillName)) < 1) {_refCharacter.(_type).(_skillName) = 1;}
    if (int(_refCharacter.(_type).(_skillName)) > PIRATES_MAX) {_refCharacter.(_type).(_skillName) = PIRATES_MAX;}
    
    return int(_refCharacter.(_type).(_skillName));
}

// Установить персонажу PIRATES, по порядку СИЛА ВОСПРИЯТИЕ РЕАКЦИЯ ЛИДЕРСТВО ТАЛАНТ ВЫНОСЛИВОСТЬ
void SetPIRATES(ref _refCharacter, int P, int I, int R, int A, int T, int E)
{
    _refCharacter.SPECIAL.Strength   = P;
    _refCharacter.SPECIAL.Perception = I;
    _refCharacter.SPECIAL.Agility    = R;
    _refCharacter.SPECIAL.Charisma   = A;
    _refCharacter.SPECIAL.Intellect  = T;
    _refCharacter.SPECIAL.Endurance  = E;
}

void SetRandPIRATES(ref _refCharacter)
{
    SetPIRATES(_refCharacter,
               (3 + rand(7)),
               (3 + rand(7)),
               (4 + rand(6)),
               (2 + rand(8)),
               (3 + rand(7)),
               (4 + rand(6)));
}

