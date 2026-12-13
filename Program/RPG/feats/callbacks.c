void Feat__Nightowl(ref chr, ref table, ref function, ref context, string funcName)
{
	int hour = GetHour();
	if (hour >= 7 && hour < 19) return;

	aref modifiers = GetAref(function, "buffModifiers");
	MergeAllModifiers(&table, &modifiers, funcName, "");
}

void Feat__Earlybird(ref chr, ref table, ref function, ref context, string funcName)
{
	int hour = GetHour();
	if (hour >= 19 || hour < 7) return;

	aref modifiers = GetAref(function, "buffModifiers");
	MergeAllModifiers(&table, &modifiers, funcName, "");
}

void Feat_Declamation_CB(ref chr, ref table, ref function, ref context, string funcName)
{
	int leadershipLevel = GetSkillAfterPenalty(chr, SKILL_LEADERSHIP);
	SetModifierFromSourceDirect(table, M_CREW_EXP_MTP, int(function.valueCrew) * int(leadershipLevel / int(function.stepCrew)), funcName);
	SetModifierFromSourceDirect(table, M_CREW_MORALE_MTP, int(function.valueCrew) * int(leadershipLevel / int(function.stepCrew)), funcName);
	SetModifierFromSourceDirect(table, M_REDUCE_DAMAGE, int(function.valueDefence) * int(leadershipLevel / int(function.stepDefence)), funcName);
	SetModifierFromSourceDirect(table, M_SHIP_RELOAD_SPEED, int(function.valueReload) * int(leadershipLevel / int(function.stepReload)), funcName);
}
