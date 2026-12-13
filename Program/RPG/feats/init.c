void ExternInitFeats()
{
	DeleteAttribute(&Feats, "list");
	DeleteAttribute(&Feats, "traits");
	DeleteAttribute(&Feats, "hobbies");
	aref list = touchattr(Feats.list);
	aref traits = touchattr(Feats.traits);
	aref hobbies = touchattr(Feats.hobbies);
	aref feat, callback, modifiers;

	feat = _InitFeat(&list, &traits, FEAT_TOUGH);
	feat.type = FEAT_TYPE_TRAIT;
	// эффект ждёт зелий

	feat = _InitFeat(&list, &traits, FEAT_WIRY);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, M_MTP_ENERGY_MAX, WIRY_MAX_ENERGY);
	SetModifier(&feat, M_DAMAGE_TO_MTP + "_" + GEN_ARCHETYPE_SOLDIER, WIRY_DAMAGE_TO_SOLDIERS);

	feat = _InitFeat(&list, &traits, FEAT_LONGARMS);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, M_STRIKE_REACH, LONGARMS_REACH);

	feat = _InitFeat(&list, &traits, FEAT_BIG_BONED);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, M_MTP_HP_MAX, BIG_BONED_MAX_HEALTH);
	SetModifier(&feat, M_DAMAGE_TO_MTP + "_" + GEN_ARCHETYPE_DUELIST, BIG_BONED_DAMAGE_TO_DUELISTS);

	feat = _InitFeat(&list, &traits, FEAT_BRUISER);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, M_EXP_RATE, -BRUISER_EXP_DEBUFF);
	SetModifier(&feat, FAST_STRIKE  + "_" + M_DAMAGE, BRUISER_DAMAGE_BUFF);
	SetModifier(&feat, FORCE_STRIKE + "_" + M_DAMAGE, BRUISER_DAMAGE_BUFF);
	SetModifier(&feat, ROUND_STRIKE + "_" + M_DAMAGE, BRUISER_DAMAGE_BUFF);
	SetModifier(&feat, BREAK_STRIKE + "_" + M_DAMAGE, BRUISER_DAMAGE_BUFF);
	SetModifier(&feat, SHOT_STRIKE + "_" + M_DAMAGE, BRUISER_DAMAGE_BUFF);

	feat = _InitFeat(&list, &traits, FEAT_BOOKWORM);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, FAST_STRIKE  + "_" + M_DAMAGE, -BOOKWORM_DAMAGE_DEBUFF);
	SetModifier(&feat, FORCE_STRIKE + "_" + M_DAMAGE, -BOOKWORM_DAMAGE_DEBUFF);
	SetModifier(&feat, ROUND_STRIKE + "_" + M_DAMAGE, -BOOKWORM_DAMAGE_DEBUFF);
	SetModifier(&feat, BREAK_STRIKE + "_" + M_DAMAGE, -BOOKWORM_DAMAGE_DEBUFF);
	SetModifier(&feat, SHOT_STRIKE + "_" + M_DAMAGE, -BOOKWORM_DAMAGE_DEBUFF);

	// ждём эффект
	feat = _InitFeat(&list, &traits, FEAT_CASANOVA);
	feat.type = FEAT_TYPE_TRAIT;
	feat.PlayerOnly = true;
	// JOKERTODO

	// Раздражительный
	feat = _InitFeat(&list, &traits, FEAT_IRRITABLE);
	feat.type = FEAT_TYPE_TRAIT;
	// ещё добавляет эффект Feat_Irritable

	feat = _InitFeat(&list, &traits, FEAT_DRUNKARD);
	feat.type = FEAT_TYPE_TRAIT;

	// Близорукий
	feat = _InitFeat(&list, &traits, FEAT_NEARSIGHTED);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, SHOT_STRIKE + "_" + M_DAMAGE, -NEARSIGHTED_DAMAGE_DEBUFF);
	SetModifier(&feat, BLADE_ITEM_TYPE + "_" + M_CRIT_DAMAGE, NEARSIGHTED_CRIT_DAMAGE_BUFF);

	// Дальнозоркий
	feat = _InitFeat(&list, &traits, FEAT_FARSIGHTED);
	feat.type = FEAT_TYPE_TRAIT;
	SetModifier(&feat, FAST_STRIKE  + "_" + M_DAMAGE, -FARSIGHTED_DAMAGE_DEBUFF);
	SetModifier(&feat, FORCE_STRIKE + "_" + M_DAMAGE, -FARSIGHTED_DAMAGE_DEBUFF);
	SetModifier(&feat, ROUND_STRIKE + "_" + M_DAMAGE, -FARSIGHTED_DAMAGE_DEBUFF);
	SetModifier(&feat, BREAK_STRIKE + "_" + M_DAMAGE, -FARSIGHTED_DAMAGE_DEBUFF);
	SetModifier(&feat, GUN_ITEM_TYPE + "_" + M_CRIT_DAMAGE, FARSIGHTED_CRIT_DAMAGE_BUFF);
	SetModifier(&feat, MUSKET_ITEM_TYPE + "_" + M_CRIT_DAMAGE, FARSIGHTED_CRIT_DAMAGE_BUFF);

	// Сова
	feat = _InitFeat(&list, &traits, FEAT_NIGHTOWL);
	feat.type = FEAT_TYPE_TRAIT;
	callback = AddCallback(&feat, CT_EQUIP, "Feat__" + FEAT_NIGHTOWL);
	modifiers = touchattr(callback.buffModifiers);
	SetModifierDirect(&modifiers, M_ENERGY_REGEN_MTP, NIGHTOWL_ENERGY_BUFF);
	SetModifierDirect(&modifiers, BLADE_ITEM_TYPE + "_" + M_CRIT_CHANCE, NIGHTOWL_CRIT_CHANCE);
	SetModifierDirect(&modifiers, GUN_ITEM_TYPE + "_" + M_CRIT_CHANCE, NIGHTOWL_CRIT_CHANCE);
	SetModifierDirect(&modifiers, MUSKET_ITEM_TYPE + "_" + M_CRIT_CHANCE, NIGHTOWL_CRIT_CHANCE);
	SetModifierDirect(&modifiers, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, NIGHTOWL_ATTACK_SPEED);
	
	// Жаворонок
	feat = _InitFeat(&list, &traits, FEAT_EARLYBIRD);
	feat.type = FEAT_TYPE_TRAIT;
	callback = AddCallback(&feat, CT_EQUIP, "Feat__" + FEAT_EARLYBIRD);
	modifiers = touchattr(callback.buffModifiers);
	SetModifierDirect(&modifiers, M_ENERGY_REGEN_MTP, EARLYBIRD_ENERGY_BUFF);
	SetModifierDirect(&modifiers, BLADE_ITEM_TYPE + "_" + M_CRIT_CHANCE, EARLYBIRD_CRIT_CHANCE);
	SetModifierDirect(&modifiers, GUN_ITEM_TYPE + "_" + M_CRIT_CHANCE, EARLYBIRD_CRIT_CHANCE);
	SetModifierDirect(&modifiers, MUSKET_ITEM_TYPE + "_" + M_CRIT_CHANCE, EARLYBIRD_CRIT_CHANCE);
	SetModifierDirect(&modifiers, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, EARLYBIRD_ATTACK_SPEED);

	// Декламация
	feat = _InitFeat(&list, &hobbies, FEAT_DECLAMATION);
	feat.type = FEAT_TYPE_HOBBY;
	// callback = AddCallback(&feat, CT_EQUIP, "Feat_Declamation_CB");
	// callback.stepCrew = 5;
	// callback.stepDefence = 10;
	// callback.stepReload = 20;
	// callback.valueCrew = 0.01;
	// callback.valueDefence = 0.01;
	// callback.valueReload = 0.02;

	feat = _InitFeat(&list, &hobbies, FEAT_GAMBLING);
	feat.type = FEAT_TYPE_HOBBY;
	SetModifier(&feat, M_SF_BONUS_CHANCE, int(GAMBLING_BONUS*100)); //интовый на самом деле

	feat = _InitFeat(&list, &hobbies, FEAT_HERBALISM);
	feat.type = FEAT_TYPE_HOBBY;

	feat = _InitFeat(&list, &hobbies, FEAT_CHESS);
	feat.type = FEAT_TYPE_HOBBY;

	feat = _InitFeat(&list, &hobbies, FEAT_HUNT);
	feat.type = FEAT_TYPE_HOBBY;
	SetModifier(&feat, GUN_ITEM_TYPE + "_" + M_RELOAD_SPEED, HUNT_RELOAD_BONUS);
	SetModifier(&feat, MUSKET_ITEM_TYPE + "_" + M_RELOAD_SPEED, HUNT_RELOAD_BONUS);
	// ещё добавляет эффект Feat_Hunt

	feat = _InitFeat(&list, &hobbies, FEAT_HAMMER_THROW);
	feat.type = FEAT_TYPE_HOBBY;
	feat.damageMtp = 0.15;
	SetModifier(&feat, BLADE_ITEM_TYPE + "_" + M_CRIT_DAMAGE, HAMMER_THROW_CRIT_DAMAGE);
	// ещё добавляет Feat_HammerThrow JOKERTODO тут эффект отбрасывания?..

	feat = _InitFeat(&list, &hobbies, FEAT_BOX);
	feat.type = FEAT_TYPE_HOBBY;
}

aref _InitFeat(ref fullList, ref sortList, string featName)
{
	touchattr(sortList.(featName));
	return touchattr(fullList.(featName));
}