
#include "battle_interface\TaskWindow\TW_init.c"

object objTask;

////////////////////////////////////////////////////////////////////////
//  TASK WINDOW
////////////////////////////////////////////////////////////////////////

void TW_SetDefines()
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	aref arDef;
	makearef(arDef, objTask.defines);
	
	// основная точка, от которой рассчитываются все остальные
	arDef.left = int(showWindow.right) / 32;
	arDef.top = (float(showWindow.hudTop) + (float(showWindow.hudBottom) - float(showWindow.hudTop))/2.5);
	
	// вертикальные расстояния
	arDef.header = int(TW_DEF_HEADER * fHtRatio);
	arDef.first_string = int(TW_DEF_FIRSTSTRING * fHtRatio);
	arDef.interval = int(TW_DEF_INTERVAL * fHtRatio);
	arDef.counter_offset = int(TW_DEF_COUNTERVOFFSET * fHtRatio);
	arDef.mark_offset = int(TW_DEF_MARKOFFSET * fHtRatio);
	arDef.bottom_space = int(TW_DEF_BOTTOMSPACE * fHtRatio);
	
	// размеры картинок
	arDef.caption = int(TW_DEF_CAPTIONHEIGHT * fHtRatio);
	arDef.mark = int(TW_DEF_MARKSIZE * fHtRatio);
	arDef.line = int(TW_DEF_LINEHEIGHT * fHtRatio);
	
	// отступы слева и справа
	arDef.indent = int(TW_DEF_INDENT * fHtRatio);
}

// Вычислить корректные координаты (каждый раз при открытии)
// TO_DO: Можно и реже по другим условиям
void TW_RecalculateLayout()
{
    int  i, num;
    aref arNode, arTask, arTexts;
    string sTask = objTask.current;
	if (sTask == "land_fight")
	{
		if (objTask.land_fight == "1_Attack")
		{
			TW_RefreshTutorialBinding("t1", "FightAttack_fast", "Tutorial_20", "ChrAltAttackBase");
			TW_RefreshTutorialBinding("t2", "FightAttack_force", "Tutorial_21", "ChrAttackBase");
			TW_RefreshTutorialBinding("t3", "FightAttack_break", "Tutorial_22", "ChrAttackBreakBase");
		}
		if (objTask.land_fight == "2_Defence")
		{
			TW_RefreshTutorialBinding("t1", "FightDefence_block", "Tutorial_24", "ChrBlock");
			TW_RefreshTutorialBinding("t2", "FightDefence_parry", "Tutorial_25", "ChrParry");
		}
	}
	
	string progressText = "";
	if (sTask == "sea")
	{
		if ("ui.texts.turn_text" in objTask) progressText = "turn_text";
		else if (objTask.sea == "3_Sails" || objTask.sea == "4_Sails") progressText = objTask.sea.bottom;
	}
	TW_ConvertOldProgressBar(progressText);
	if (progressText == "" && "ui.images.progress_track" in objTask) TW_ClearProgressBar();

	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	
	makearef(arTask, objTask.(sTask));
    makearef(arTexts, objTask.ui.texts);
    num = GetAttributesNum(arTexts);
    for(i=0; i<num; i++)
    {
        arNode = GetAttributeN(arTexts, i);
        arNode.layoutY = int(objTask.defines.top) + int(int(arNode.base.pos.y) * fHtRatio);
        if(CheckAttribute(arNode, "base.scale"))
            arNode.scale = float(arNode.base.scale) * fHtRatio;
		else
			arNode.scale = fHtRatio;
    }

/*
    TO_DO: Когда будут ещё картинки, их тоже нужно подгонять по x

    makearef(arTask, objTask.ui.images);
    num = GetAttributesNum(arTask);
    for(i=0; i<num; i++)
    {
        arNode = GetAttributeN(arTask, i);

        if(arImage.picture == "background") continue;

        if(CheckAttribute(arNode, "pos"))
        {
            // Уже было выставлено, адаптируем текущие
            
        }
        else
        {
            arNode.pos = arNode.base.pos.x1 + "," +
                         arNode.base.pos.y1 + "," +
                         arNode.base.pos.x2 + "," +
                         arNode.base.pos.y2;
        }
    }
*/

    // Установить размер подложки и раздать всем x-координаты
    TW_SetBack(progressText);
    
    aref ui;
    makearef(ui, objTask.ui);
    if(!UIGroup_IsRegistered("tutorial"))
        UIGroup_Register("tutorial", ui, UI_GROUP_LAND + UI_GROUP_SEA + UI_GROUP_WM, UI_GROUP_REQUEST);
    objTask.ui.visible = true;
    TW_RequestRefresh();

}

// TO_DO: RECALCULATE
void TW_SetBack(string progressText)
{
    int iTemp;
    int width  = 0;
    int height = 0;
    float scale;
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;

    aref arTextRoot, arText, arImage, arDef, arTask;
    string sTask = objTask.current;
	makearef(arTask, objTask.(sTask));
    makearef(arTextRoot, objTask.ui.texts);
    makearef(arImage, objTask.ui.images.background);
	makearef(arDef, objTask.defines);
	arImage.group   = "TUTORIAL_BACK1";
    arImage.picture = "background";
	
	int base_x1, base_y1, base_x2, base_y2;
	base_x1 = int(arDef.left);
	base_y1 = int(arDef.top);
	
	int x1, y1, x2, y2;

    // Pre-calculated values
    bool bFixW = CheckAttribute(arTask, "fixWidth");
    bool bFixH = CheckAttribute(arTask, "fixHeight");

	int maxY = 0;
	int num = GetAttributesNum(arTextRoot);
	int i;
    // Dynamic values
    if(!bFixW)
    {
        // Get max text width
        for(i=0; i<num; i++)
        {
            arText = GetAttributeN(arTextRoot, i);
            scale  = 1.0;
            if(CheckAttribute(arText, "scale")) 
				scale = float(arText.scale);
            iTemp = GetStringWidth(arText.text, arText.font, scale);
            if(iTemp > width)
				width = iTemp;
        }
    }
	if(!bFixH)
	{
		// Get max text height
		for(i=0; i<num; i++)
        {
            arText = GetAttributeN(arTextRoot, i);
            iTemp = int(arText.layoutY);
            if(iTemp > maxY)
				maxY = iTemp;
        }
	}
	
	if(bFixW)
		width = TW_GetFixWidth(arTask);
	
	height = maxY - base_y1;

	base_x2 = base_x1 + width + int(arDef.indent) * 2;
	int center = base_x1 + (base_x2 - base_x1) / 2;

    if(bFixH)
        base_y2 = base_y1 + int(objTask.(sTask).fixHeight);
    else
        base_y2 = base_y1 + height + int(arDef.bottom_space);
	
	if(base_x2 - base_x1 > int(arDef.first_string) + int(arDef.interval) + int(arDef.bottom_space))
		arImage.group = "TUTORIAL_BACK2";

	if (progressText != "")
	{
		aref instruction = touchattr(objTask.ui.texts.(progressText));
		int inset = int(arDef.indent);
		int progressTop = int(instruction.layoutY) + int(arDef.interval);
		int progressBottom = progressTop + func_max(1, int(TW_DEF_PROGRESS_HEIGHT * fHtRatio));
		TW_LayoutProgressBar(base_x1 + inset, base_x2 - inset, progressTop, progressBottom);
		base_y2 = func_max(base_y2, progressBottom + inset);
	}

    arImage.pos = GetPosString(base_x1, base_y1, base_x2, base_y2);
	
	// caption - полоска сверху
	makearef(arImage, objTask.ui.images.back_caption);
	arImage.group = "LE_ICONS";
    arImage.picture = "captionback";
	x1 = base_x1;
	x2 = base_x2;
	y1 = base_y1;
	y2 = base_y1 + int(arDef.caption);
	arImage.pos = GetPosString(x1, y1, x2, y2);
	
	// line - черта
	makearef(arImage, objTask.ui.images.back_line);
	arImage.group = "LE_ICONS";
    arImage.picture = "border_hs2";
	x1 = base_x1;
	x2 = base_x2;
	y1 = base_y1 + int(arDef.caption);
	y2 = base_y1 + int(arDef.caption) + int(arDef.line);
	arImage.pos = GetPosString(x1, y1, x2, y2);
	
	// exclamation - восклицательный знак
	makearef(arImage, objTask.ui.images.back_mark);
	arImage.group = "MARKERS";
    arImage.picture = "exclamation";
	x1 = center - int(arDef.mark) / 2;
	x2 = center + int(arDef.mark) / 2;
	y1 = base_y1 - int(arDef.mark) + int(arDef.mark_offset);
	y2 = base_y1 + int(arDef.mark_offset);
	arImage.pos = GetPosString(x1, y1, x2, y2);
	
	string sAlign;
    for(i=0; i<num; i++)
    {
        arText = GetAttributeN(arTextRoot, i);
		sAlign = "left";
        if(CheckAttribute(arText, "align"))
			sAlign = arText.align;
		
		switch(sAlign)
		{
			case "left":	
				arText.layoutX = base_x1 + int(arDef.indent);
				break;
			case "center":
				arText.layoutX = center;
				break;
			case "right":
				arText.layoutX = base_x2 - int(arDef.indent);
				break;
		}
        arText.pos = arText.layoutX + "," + arText.layoutY;
	}
}

// Подхватить прогресс из сохранений с процентным счётчиком.
void TW_ConvertOldProgressBar(string progressText)
{
	if ("ui.texts.turn_text_percents" in objTask)
	{
		if (progressText == "turn_text")
		{
			float turn = float(objTask.ui.texts.turn_text_percents.count);
			objTask.sea.turnProgress = turn;
			objTask.ui.images.progress_track.fraction = fClamp(0.0, 1.0, turn / PId2);
		}
		DeleteAttribute(&objTask, "ui.texts.turn_text_percents");
	}
	if ("ui.texts.sail_progress" in objTask)
	{
		if (progressText != "" && progressText != "turn_text")
			objTask.ui.images.progress_track.fraction = objTask.ui.texts.sail_progress.percent$int(0) / 100.0;
		DeleteAttribute(&objTask, "ui.texts.sail_progress");
	}
	if ("ui.images.sail_progress_track" in objTask)
	{
		DeleteAttribute(&objTask, "ui.images.sail_progress_track");
		DeleteAttribute(&objTask, "ui.images.sail_progress_fill");
	}
}

// Разместить золотую полоску под активной строкой.
void TW_LayoutProgressBar(int left, int right, int top, int bottom)
{
	aref track = touchattr(objTask.ui.images.progress_track);
	track.group = "LOYALITY_REPUTATION";
	track.picture = "loyality_background";
	track.color = argb(255, 128, 128, 128);
	track.priority = 10001;
	track.left = left;
	track.right = right;
	track.top = top;
	track.bottom = bottom;
	track.pos = GetPosString(left, top, right, bottom);
	TW_UpdateProgressBar(track.fraction$float(0.0), true);
}

// Обрезать золотую заливку до текущей отметки.
void TW_UpdateProgressBar(float fraction, bool refreshLayout = false)
{
	aref track = touchattr(objTask.ui.images.progress_track);
	track.fraction = fraction;
	int left = int(track.left);
	int fillRight = left + int((int(track.right) - left) * fraction);
	if (!refreshLayout && track.fillRight$int(-1) == fillRight) return;
	track.fillRight = fillRight;

	aref fill = touchattr(objTask.ui.images.progress_fill);
	fill.texture = "interfaces\le\loyality_reputation_bars.dds";
	fill.color = argb(255, 128, 128, 128);
	fill.priority = 10002;
	fill.uv = "0,0.25," + fraction + ",0.5";
	fill.pos = GetPosString(left, int(track.top), fillRight, int(track.bottom));
	TW_RequestRefresh();
}

// Очистить полоску и сохранённый отсчёт упражнения.
void TW_ClearProgressBar()
{
	DeleteAttribute(&objTask, "sea.turnProgress");
	DeleteAttribute(&objTask, "sea.battleSailsStartDistance");
	DeleteAttribute(&objTask, "sea.sailsStartDistance");
	DeleteAttribute(&objTask, "ui.images.progress_track");
	DeleteAttribute(&objTask, "ui.images.progress_fill");
	TW_RequestRefresh();
}

// Открыть требуемый таск
void TW_Open(string attr)
{
    objTask.current = attr;
    TW_RecalculateLayout();
    DeleteAttribute(&objTask, "Stop");

    // Метод для анимаций
    // aref arTask;
    // makearef(arTask, objTask.(attr));
    // Event("TW_Update", "a", arTask);
}

// Временно закрыть окно, приостановить обработчики
// Когда таск ещё не окончен, но выключается BI/LI
void TW_Close()
{
    if(!bGlobalTutor || CheckAttribute(&objTask, "Stop")) return;

    objTask.Stop = "";
    objTask.ui.visible = false;
    TW_RequestRefresh();
}

// Заново открыть текущий таск
// Когда снова включается BI/LI, таск продолжается
void TW_Init()
{
	TW_SetDefines();
    if(!TW_IsActive()) return;
    TW_Open(objTask.current);
}

// Завершить текущий таск
#event_handler("TW_Release", "TW_Release");
void TW_Release()
{
	if ("ui.images.progress_track" in objTask) TW_ClearProgressBar();
    DeleteAttribute(&objTask, "current");
    TW_Close();
    UIGroup_Unregister("tutorial");
}

// Проверки в скриптах
bool TW_IsActive()
{
    return bGlobalTutor && CheckAttribute(&objTask, "current");
}

// Процессирование
#event_handler("TW_Update", "TW_Update");
void TW_Update()
{
    if(CheckAttribute(&objTask, "Stop")) return;

    aref  arTask = GetEventData();
    float dltTime = GetRealDeltaTime();

    if(CheckAttribute(arTask, "handlers"))
    {
        aref arHand;
        string func;
        makearef(arHand, arTask.handlers);
        int num = GetAttributesNum(arHand);
        for(int i=0; i<num; i++)
        {
            func = GetAttributeName(GetAttributeN(arHand, i));
            call func(arTask, dltTime);
        }
    }

    PostEvent("TW_Update", 0, "a", arTask);
}

// Сбросить временные атрибуты, мгновенно закончить анимации
void TW_Refresh()
{

}

// Удалить все ноды, кроме подложки
void TW_Reset(aref arTask)
{
    TW_ClearProgressBar();
    DeleteAttribute(&objTask, "ui.texts");
  //DeleteAttribute(arTask, "images");
    DeleteAttribute(arTask, "counters");
    DeleteAttribute(arTask, "percents");
  //DeleteAttribute(arTask, "lines");
    DeleteAttribute(arTask, "fixWidth");
    DeleteAttribute(arTask, "fixHeight");
    DeleteAttribute(arTask, "bottom");
}

////////////////////////////////////////////////////////////////////////
//  TEXT COLORS
////////////////////////////////////////////////////////////////////////

void TW_ColorDefault(aref arText) {arText.color = argb(255, 255, 255, 255); TW_RequestRefresh();}
void TW_ColorHead(aref arText)    {arText.color = argb(255, 240, 175, 95); TW_RequestRefresh();}
void TW_ColorDone(aref arText)    {arText.color = argb(255, 128, 220, 128); TW_RequestRefresh();}
void TW_ColorWeak(aref arText)    {arText.color = argb(200, 200, 200, 200); TW_RequestRefresh();}

////////////////////////////////////////////////////////////////////////
//  HANDLERS
////////////////////////////////////////////////////////////////////////

// Счётчики
bool TW_IncreaseCounter(string sTask, string sParent, int add)
{
    aref arCnt;
    sParent += "_cnt";
    makearef(arCnt, objTask.ui.texts.(sParent));
    if(arCnt.end == "1") return false;
	
	if(abs(add) > 0)
		TW_RestartTimer();

    arCnt.count = int(arCnt.count) + add;
    if(int(arCnt.count) >= int(arCnt.max))
    {
        arCnt.text = arCnt.max + "/" + arCnt.max;
        arCnt.count = arCnt.max;
        arCnt.end = "1";
        TW_ColorDone(arCnt);

        sParent = arCnt.parent;
        makearef(arCnt, objTask.ui.texts.(sParent));
        TW_ColorWeak(arCnt);
        return true;
    }

    arCnt.text = arCnt.count + "/" + arCnt.max;
    TW_RequestRefresh();
    return false;
}

bool TW_CheckCounter(string sTask, string sParent)
{
	aref arCnt;
    sParent += "_cnt";
    makearef(arCnt, objTask.ui.texts.(sParent));
    if(CheckAttribute(arCnt, "end") && arCnt.end == "1")
		return true;
	return false;
}

// Обновить упражнение по фактическому изменению курса за кадр.
void TW_UpdateSeaTurn()
{
	float heading = float(pchar.Ship.Ang.y);
	float previousHeading = TEV.Tutor.BackAY$float(heading);
	TEV.Tutor.BackAY = heading;
	if (heading == previousHeading) return;

	float turned = GetAngleDelta(heading, previousHeading) * 2.0;
	if (turned <= 0.0) return;
	TW_RestartTimer();
	float turn = objTask.sea.turnProgress$float(0.0) + turned;
	objTask.sea.turnProgress = turn;
	TW_UpdateProgressBar(fClamp(0.0, 1.0, turn / PId2));

	if (turn < PId2) return;
	TW_ColorWeak(TW_GetTextARef("turn_text"));
	TW_FinishSea_1_Turn();
}

// Индикатор выполнения (полоска)
void TW_IncreaseLine(string sTask, string sParent, float add)
{

}

void TW_SetTaskTimer(aref arTask, string sTask)
{
	if(!CheckAttribute(arTask, "timer"))
		PostEvent("TW_RefreshTimer", 1000);
	arTask.timer = TW_TASK_TIMER;
	arTask.timer.task = sTask;
}

#event_handler("TW_RefreshTimer", "TW_RefreshTimer");
void TW_RefreshTimer()
{
	string sTask = objTask.current;
	aref arTask;
	makearef(arTask, objTask.(sTask));
	if(!CheckAttribute(arTask, "timer"))
		return;
	int iCurTimer = int(arTask.timer);
	Log_TestInfo("Таймер задачи " + GetAttributeValue(arTask) + " из раздела " + GetAttributeName(arTask) + ": " + iCurTimer);
	iCurTimer--;
	if(iCurTimer <= 0)
	{
		if(!CheckAttribute(arTask, "timer.task"))
			return;
		string sFinishTask = arTask.timer.task;
		DeleteAttribute(arTask, "timer");
		string sFunction = "TW_Finish" + GetAttributeName(arTask) + "_" + sFinishTask;
		call sFunction();
		return;
	}
	arTask.timer = iCurTimer;
	PostEvent("TW_RefreshTimer", int(1000 * GetTimeScale()));
}

void TW_RestartTimer()
{
	string sTask = objTask.current;
	objTask.(sTask).timer = TW_TASK_TIMER;
}

void TW_DeleteTimer()
{
	string sTask = objTask.current;
	DeleteAttribute(&objTask, sTask + ".timer");
}

////////////////////////////////////////////////////////////////////////
//  TEXT
////////////////////////////////////////////////////////////////////////

aref TW_GetTextARef(string sText)
{
    aref arText;
    string sTask = objTask.current;
    makearef(arText, objTask.ui.texts.(sText));
    return arText;
}

void TW_AddBottomText(string curText, string Text, string Color)
{
    aref arText, arTextUp;
    string sTask = objTask.current;
    makearef(arText, objTask.ui.texts.(curText));

    arTextUp = TW_GetBottom(sTask);
    arText.font = arTextUp.font;
    arText.base.pos.y = int(arTextUp.base.pos.y) + TW_DEF_INTERVAL;
    arText.base.scale = arTextUp.base.scale;
    arText.text = Text;
    TW_MarkBottom(sTask, curText);

    Color = "TW_Color" + Color;
    call Color(arText);
	
	if(CheckAttribute(&objTask, sTask + ".timer"))
		TW_RestartTimer();
}

void TW_MarkBottom(string sTask, string sText)
{
    aref arTask, arText;
    makearef(arTask, objTask.(sTask));
    arTask.bottom = sText;
}

aref TW_GetBottom(string sTask)
{
    string sText;
    aref arTask, arText;
    makearef(arTask, objTask.(sTask));

    if(CheckAttribute(arTask, "bottom"))
    {
        sText = arTask.bottom;
        makearef(arText, objTask.ui.texts.(sText));
        return arText;
    }
    else
    {
        aref arTextRoot, arBottom;
        makearef(arTextRoot, objTask.ui.texts);
        int curH, height = 0;
        int num = GetAttributesNum(arTextRoot);
        for(int i = num-1; i>=0; i--)
        {
            arText = GetAttributeN(arTextRoot, i);
            curH = int(arText.base.pos.y);
            if(curH > height)
            {
                makearef(arBottom, arText);
                height = curH;
            }
        }
        TW_MarkBottom(sTask, GetAttributeName(arBottom));
        return arBottom;
    }

    Log_TestInfo("objTask." + sTask + " has no texts");
    return ErrorAttr();
}

int TW_GetFixWidth(aref arTask)
{
    aref arText, arBase;
	makearef(arBase, arTask.base_text);
    int iTemp =0;
	int widthL = 0;
	int	widthR = 0;
    float scale;
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
    int num = GetAttributesNum(arBase);
    for(int i=0; i<num; i++)
    {
        arText = GetAttributeN(arBase, i);
        scale  = fHtRatio;
        if(CheckAttribute(arText, "scale"))
			scale = float(arText.scale) * fHtRatio;
        iTemp = GetStringWidth(arText.text, arText.font, scale);
		if(!CheckAttribute(arText, "align") || arText.align == "left")
		{
			if(iTemp > widthL)
				widthL = iTemp;
		}
		else if(arText.align == "right")
		{
			if(iTemp > widthR)
				widthR = iTemp;
		}
    }
	if(widthR > 0)
		return widthL + int(objTask.defines.indent) + widthR;
	
	return widthL;
}

// Показать актуальную кнопку обучалки с пометкой удержания.
string TW_GetTutorialKeyImage(string controlName, string groupName)
{
	controlName = CI_GetTutorialControl(controlName);
	string keyImage = GKIC(controlName, groupName);
	if (keyImage != "NONE" && CI_IsControlHold(controlName, groupName))
		keyImage += " (" + DLG_Convert("ControlHoldActivation", "") + ")";
	return keyImage;
}

// Обновить подпись и её образец для расчёта ширины, сохранив прогресс задания.
void TW_RefreshTutorialBinding(string baseRow, string textRow, string textKey, string controlName)
{
	string text = StringFromKey(textKey, TW_GetTutorialKeyImage(controlName, "FightModeControls"));
	objTask.land_fight.base_text.(baseRow).text = text;
	objTask.ui.texts.(textRow).text = text;
}

// TW_GetKeyImageChar
string GKIC(string controlName, string groupName)
{
    if(!CheckAttribute(&objControlsState, "keygroups." + groupName + "." + controlName))
        return "NONE";

    string KeyName = objControlsState.keygroups.(groupName).(controlName);
    if(KeyName == "") return "NONE";
	if(CheckAttribute(&objControlsState, "keygroups.AltPressedGroup." + controlName))
		return objControlsState.key_codes.vk_menu.img + objControlsState.key_codes.(KeyName).img;
    return objControlsState.key_codes.(KeyName).img;
}

void TW_RequestRefresh()
{
    UIGroup_RequestRefresh("tutorial");
}

void TW_SetText(string name, string value)
{
    if(CheckAttribute(&objTask, "ui.texts." + name + ".text") && objTask.ui.texts.(name).text == value)
		return;
    objTask.ui.texts.(name).text = value;
    TW_RequestRefresh();
}
