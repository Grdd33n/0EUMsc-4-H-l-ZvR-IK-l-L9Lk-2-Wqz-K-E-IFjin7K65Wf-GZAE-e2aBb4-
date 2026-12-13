#define CONTROLS_DESC_PINNED_SCALE 0.75
#define CONTROLS_DESC_PINNED_TEXT_OFFSET 3
#define CONTROLS_DESC_PINNED_BACK_SCALE 0.85

object objControlsDescState;

bool ControlsDescInitialized(string sMode)
{
	string sPath = "dynamic." + sMode + "_controls.layout";
	if (sMode == "land")
		return sPath in &objLandInterface;
	return sPath in &BattleInterface;
}

void ControlsDescUpdate_SeaRepair()
{
	if (!bSeaActive || bAbordageStarted || !IsEntity(&BattleInterface) || !ControlsDescInitialized("sea"))
		return;
	bool bAvailable = CheckInstantRepairCondition(pchar);
	aref arState = touchattr(objControlsDescState.sea);
	if ("repairAvailable" in arState && sti(arState.repairAvailable) == bAvailable)
		return;
	arState.repairAvailable = bAvailable;
	ControlsDescUpdate_Sea();
}

aref GetControlsDesc(string sMode, bool bBack = false)
{
	string sName = sMode + (bBack ? "_controls_back" : "_controls");
	if (sMode == "land")
		return touchattr(objLandInterface.dynamic.(sName));
	return touchattr(BattleInterface.dynamic.(sName));
}

void InitControlsDesc(string sMode)
{
	aref arGroup = GetControlsDesc(sMode);
	aref arBack = GetControlsDesc(sMode, true);
	DeleteAttribute(arGroup, "");
	DeleteAttribute(arBack, "");
	DeleteAttribute(&objControlsDescState, sMode);
	
	objControlsDescState.(sMode).count = 0;
	objControlsDescState.(sMode).stack = 0;
	
	arBack.layer = 0;
	arGroup.layer = 1;
	arBack.visible = false;
	arGroup.visible = false;

	float fScale = float(showWindow.hudHeight) / iHudScale;
	aref arLayout = touchattr(arGroup.layout);
	arLayout.scale = fScale;
	arLayout.step = RecalculateVIcon(int(45 * fScale));
	arLayout.keyX = int(showWindow.left) + RecalculateHIcon(int(75 * fScale));
	arLayout.descX = int(showWindow.left) + RecalculateHIcon(int(105 * fScale));
	arLayout.backX = int(showWindow.left) + RecalculateHIcon(int(50 * fScale));
	arLayout.keyFont = "KEYBOARD_SYMBOL";
	arLayout.descFont = "interface_normal";
	arLayout.backFont = "Info_fader_ls";
	arLayout.keyScale = 0.9 * fScale;
	arLayout.descScale = 1.3 * fScale;
	arLayout.backScale = 0.6 * fScale;
	arLayout.keyAlign = "center";
	arLayout.descAlign = "left";
	arLayout.backAlign = "left";
	arLayout.holdOffsetX = RecalculateHIcon(int(-44 * fScale));
	arLayout.holdOffsetY = RecalculateVIcon(int(6 * fScale));
	arLayout.holdWidth = RecalculateHIcon(int(28 * fScale));
	arLayout.holdHeight = RecalculateVIcon(int(28 * fScale));
	arLayout.holdDescOffset = 0;
}

void InitControlsDesc_Land()
{
	InitControlsDesc("land");
	aref arLayout = touchattr(objLandInterface.dynamic.land_controls.layout);
	float fScale = arLayout.scale;
	arLayout.bottom = int(showWindow.hudBottom) - RecalculateVIcon(int(69 * fScale));
	arLayout.keyX = int(showWindow.right) - RecalculateHIcon(int(85 * fScale));
	arLayout.descX = int(showWindow.right) - RecalculateHIcon(int(95 * fScale));
	arLayout.backX = int(showWindow.right) + RecalculateHIcon(int(210 * fScale));
	arLayout.descOffsetY = RecalculateVIcon(int(5 * fScale));
	arLayout.backOffsetY = RecalculateVIcon(int(-1 * fScale));
	arLayout.keyAlign = "left";
	arLayout.descAlign = "right";
	arLayout.backAlign = "right";
	arLayout.backFont = "Info_fader_rs";
	arLayout.holdOffsetX = RecalculateHIcon(int(-32 * fScale));
	arLayout.holdDescOffset = RecalculateHIcon(int(-32 * fScale));
}

void InitControlsDesc_Sea()
{
	InitControlsDesc("sea");
	aref arLayout = touchattr(BattleInterface.dynamic.sea_controls.layout);
	float fScale = arLayout.scale;
	arLayout.bottom = int(showWindow.hudBottom) - RecalculateVIcon(int(83 * fScale));
	arLayout.descOffsetY = RecalculateVIcon(int(3 * fScale));
	arLayout.backOffsetY = RecalculateVIcon(int(-3 * fScale));
}

void InitControlsDesc_WorldMap()
{
	InitControlsDesc("worldmap");
	aref arLayout = touchattr(BattleInterface.dynamic.worldmap_controls.layout);
	float fScale = arLayout.scale;
	arLayout.bottom = int(showWindow.hudBottom) - RecalculateVIcon(int(69 * fScale));
	arLayout.descOffsetY = RecalculateVIcon(int(4 * fScale));
	arLayout.backOffsetY = RecalculateVIcon(int(-2 * fScale));
}

// обновление переиспользует строки; оформление сохраняется до следующего инита
int BeginControlsDescUpdate(string sMode)
{
	aref arState = touchattr(objControlsDescState.(sMode));
	int count = arState.count;
	arState.count = 0;
	arState.stack = 0;
	return count;
}

void EndControlsDescUpdate(string sMode, int previousCount)
{
	aref arGroup = GetControlsDesc(sMode);
	aref arBack = GetControlsDesc(sMode, true);
	aref arState = touchattr(objControlsDescState.(sMode));
	for (int i = int(arState.count); i < previousCount; i++)
	{
		string row = "row" + i;
		DeleteAttribute(arGroup, "texts." + row + "key");
		DeleteAttribute(arGroup, "texts." + row + "desc");
		DeleteAttribute(arGroup, "images." + row);
		DeleteAttribute(arBack, "texts." + row);
		DeleteAttribute(arState, row);
	}
	bool bVisible = int(arState.count) > 0;
	if (sti(arGroup.visible) != bVisible)
		arGroup.visible = bVisible;
	if (sti(arBack.visible) != bVisible)
		arBack.visible = bVisible;
}

void AddControlDesc(string sMode, string sControl, string sDescr = "", int color = -1, string bindingGroup = "")
{
	AddControlDescRow(sMode, sControl, sDescr, color, bindingGroup, false, 0, 0);
}

void AddControlDescPinned(string sMode, string sControl, int x, int y, string sDescr = "", int color = -1, string bindingGroup = "")
{
	AddControlDescRow(sMode, sControl, sDescr, color, bindingGroup, true, x, y);
}

void AddControlDescRow(string sMode, string sControl, string sDescr, int color, string bindingGroup, bool bPinned, int pinX, int pinY)
{
	aref arGroup = GetControlsDesc(sMode);
	aref arBack = GetControlsDesc(sMode, true);
	aref arLayout = touchattr(arGroup.layout);
	aref arState = touchattr(objControlsDescState.(sMode));
	int index = arState.count;
	string row = "row" + index;
	arState.count = index + 1;

	string sKey = (bindingGroup == "") ? GetKeyCodeImg(sControl) : GKIC(sControl, bindingGroup);
	bool bHold = sKey != "" && CI_IsControlHold(sControl, bindingGroup);
	if (sDescr == "")
		sDescr = GetConvertStr(sControl, "ControlsNames.txt");

	float fMul = 1.0;
	int y, keyX, descX, backX, holdOffsetX;
	string keyAlign, descAlign, backAlign, backFont;
	if (bPinned)
	{
		fMul = CONTROLS_DESC_PINNED_SCALE;
		float fPin = float(arLayout.scale) * fMul;
		y = pinY;
		keyX = pinX;
		descX = pinX + RecalculateHIcon(int(30 * fPin));
		backX = pinX - RecalculateHIcon(int(25 * fPin));
		holdOffsetX = RecalculateHIcon(int(-44 * fPin));
		keyAlign = "center";
		descAlign = "left";
		backAlign = "left";
		backFont = "Info_fader_ls";
	}
	else
	{
		int stack = arState.stack;
		arState.stack = stack + 1;
		y = int(arLayout.bottom) - stack * int(arLayout.step);
		keyX = int(arLayout.keyX);
		descX = int(arLayout.descX);
		if (bHold)
			descX += int(arLayout.holdDescOffset);
		backX = int(arLayout.backX);
		holdOffsetX = int(arLayout.holdOffsetX);
		keyAlign = arLayout.keyAlign;
		descAlign = arLayout.descAlign;
		backAlign = arLayout.backAlign;
		backFont = arLayout.backFont;
	}

	string place = (bPinned ? "p" : "s") + keyX + "," + y;
	if (row in arState && arState.(row).control == sControl && arState.(row).key == sKey && arState.(row).description == sDescr && sti(arState.(row).color) == color && sti(arState.(row).hold) == bHold && arState.(row).place == place)
		return;
	arState.(row).control = sControl;
	arState.(row).key = sKey;
	arState.(row).description = sDescr;
	arState.(row).color = color;
	arState.(row).hold = bHold;
	arState.(row).place = place;

	string keyName = row + "key";
	string descName = row + "desc";
	int backY = y + int(float(arLayout.backOffsetY) * fMul);
	int descY = y + int(float(arLayout.descOffsetY) * fMul);
	float backScale = float(arLayout.backScale) * fMul;
	if (bPinned)
	{
		descY += RecalculateVIcon(int(CONTROLS_DESC_PINNED_TEXT_OFFSET * float(arLayout.scale) * fMul));
		backScale *= CONTROLS_DESC_PINNED_BACK_SCALE;
	}
	SetControlDescText(touchattr(arBack.texts.(row)), backFont, backScale, argb(155,255,255,255), backX, backY, backAlign, "1");
	SetControlDescText(touchattr(arGroup.texts.(keyName)), arLayout.keyFont, float(arLayout.keyScale) * fMul, color, keyX, y, keyAlign, sKey);
	SetControlDescText(touchattr(arGroup.texts.(descName)), arLayout.descFont, float(arLayout.descScale) * fMul, color, descX, descY, descAlign, sDescr);
	if (bHold)
	{
		int left = keyX + holdOffsetX;
		int top = y + int(float(arLayout.holdOffsetY) * fMul);
		arGroup.images.(row).group = "EQUIP_ICONS";
		arGroup.images.(row).picture = "time";
		arGroup.images.(row).color = color;
		arGroup.images.(row).pos = left + "," + top + "," + (left + int(float(arLayout.holdWidth) * fMul)) + "," + (top + int(float(arLayout.holdHeight) * fMul));
	}
	else
		DeleteAttribute(arGroup, "images." + row);
}

void SetControlDescText(aref arNode, string font, float scale, int color, int x, int y, string align, string text)
{
	arNode.font = font;
	arNode.scale = scale;
	arNode.color = color;
	arNode.pos = x + "," + y;
	arNode.align = align;
	arNode.text = text;
}

void AddControlDesc_SeaAbility(string sControl, string sAbility, bool bAvailable, bool dimUnavailable = false)
{
	string sText = GetConvertStr(sAbility, "AbilityDescribe.txt");
	int color = ARGB_Color("white");
	if (!bAvailable)
	{
		if (dimUnavailable)
			color = argb(155,255,255,255);
		int active = AbilityTimeDuration("active", sAbility);
		int delay = AbilityTimeDuration("delay", sAbility);
		if (active > 0)
		{
			sText += " : " + active;
			color = argb(255,255,255,192);
		}
		else if (delay > 0)
		{
			sText += " : " + delay;
			color = argb(155,255,64,64);
		}
	}
	AddControlDesc("sea", sControl, sText, color);
}
