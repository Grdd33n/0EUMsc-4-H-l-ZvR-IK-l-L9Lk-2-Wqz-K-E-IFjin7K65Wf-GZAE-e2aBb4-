// здесь надо будет задать параметры отображения
#define NOTES_TEXT_FONT "interface_normal"
#define NOTES_TEXT_SCALE 1.35

#define NOTES_BACK_TEXTURE "interfaces\le\battle_interface\info_fader_r.tga.tx"
#define NOTES_BACK_UV "0.0,0.0,1.0,1.0"

#define NOTES_ICON_GROUP "NOTIFICATIONS"
#define NOTES_ICON_WIDTH 52
#define NOTES_ICON_HEIGHT 52

#define NOTES_WIDTH 1200
#define NOTES_HEIGHT 52
#define NOTES_ICON_OFFSET 22
#define NOTES_TEXT_OFFSET_L 150
#define NOTES_TEXT_OFFSET_R 22
#define NOTES_OFFSET_Y 18

#define NOTES_TOP_LAND 0.15
#define NOTES_TOP_SEA_TOP 0.1
#define NOTES_TOP_SEA_BOTTOM 0.6
#define NOTES_TOP_MAP 0.4

#define NOTES_LIFETIME 4.0
#define NOTES_COOLDOWN 1.0
#define NOTES_MOVE_TIME 0.75

#define NOTES_MAXIMUM 5

object NotificationsNew;

string GetXYString(int x, int y)
{
	return string(x) + "," + string(y);
}

void InitNotifications()
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	if (!CheckAttribute(&NotificationsNew, "pool_active.notes"))
	{
		NotificationsNew.pool_active.notes = 0;
		NotificationsNew.cooldown = -1.0;
		NotificationsNew.refreshing = false;
	}
	// регистрируем на одну группу больше, чтобы последняя была для момента, когда первая ещё не ушла, а последняя уже выходит
	for (int i = 0; i < NOTES_MAXIMUM + 1; i++)
	{
		string sGroupName = "note_" + i;
		aref arGroup = touchattr(NotificationsNew.pool_active.groups.(sGroupName));
		if (!CheckAttribute(arGroup, "visible")) arGroup.visible = false;
		aref arElement = touchattr(arGroup.images.back);
		arElement.texture = NOTES_BACK_TEXTURE;
		arElement.uv = NOTES_BACK_UV;
		arElement = touchattr(arGroup.texts.note);
		arElement.font = NOTES_TEXT_FONT;
		arElement.scale = (NOTES_TEXT_SCALE * fHtRatio);
		arElement.align = "right";
		arElement.color = ARGB_Color("white");
		arElement = touchattr(arGroup.images.icon);
		arElement.group = arElement.group$string(NOTES_ICON_GROUP);
		if (!UIGroup_IsRegistered(sGroupName))
			UIGroup_Register(sGroupName, arGroup, UI_GROUP_LOG, UI_GROUP_FRAME);
	}
	Notifications_Resize();
	if (sti(NotificationsNew.pool_active.notes) > 0)
		SetEventHandler("frame", "Notifications_Update", 0);
	else DelEventHandler("frame", "Notifications_Update");
}

void Notification(string sText, string sPic, string sIconGroup = NOTES_ICON_GROUP)
{
	if("systeminfo.NoNotifications" in pchar)
		return;
	if (!CheckAttribute(&NotificationsNew, "pool_active.notes"))
		InitNotifications();
	SetEventHandler("frame", "Notifications_Update", 0);
	Notifications_Resize();
	
	int notesNum = int(NotificationsNew.pool_active.notes);
	if (notesNum < NOTES_MAXIMUM)	// в активный пул
	{
		string sGroupName = "note_" + (notesNum);
		aref arGroup = touchattr(NotificationsNew.pool_active.groups.(sGroupName));
		aref arElement = touchattr(arGroup.texts.note);
		arElement.text = sText;
		arElement = touchattr(arGroup.images.icon);
		arElement.group = sIconGroup;
		arElement.picture = sPic;
		NotificationsNew.pool_active.notes = notesNum + 1;
		arGroup.visible = true;
		Notification_Launch(notesNum);
		return;
	}
	
	// в отложенный пул
	aref arPool = touchattr(NotificationsNew.pool_ext);
	notesNum = @arPool;
	int curIdx = 0;
	if (notesNum > 0)
	{
		aref arLastNote = GetAttributeN(arPool, notesNum - 1);
		curIdx = int(arLastNote.idx) + 1;
	}
	string sCurNote = "note_" + curIdx;
	aref arNote = touchattr(arPool.(sCurNote));
	arNote.idx = curIdx;
	arNote.text = sText;
	arNote.icon = sPic;
	arNote.group = sIconGroup;
}

// Прогресс по времени восстанавливаем из позиции: отдельный таймер не нужен.
float Notification_Ease(float progress, string direction)
{
	// быстрый выезд освобождает место до заметного подъёма следующей строки
	if (direction == "right")
		return 1.0 - (1.0 - progress) * (1.0 - progress);
	// въезд набирает скорость позже подъёма, затем плавно тормозит
	if (direction == "left")
	{
		if (progress < 0.7)
			return 0.7 * pow(progress / 0.7, 3.0);
		return 1.0 - 0.3 * pow((1.0 - progress) / 0.3, 3.0);
	}
	if (progress < 0.5)
		return 4.0 * progress * progress * progress;
	return 1.0 - 4.0 * pow(1.0 - progress, 3.0);
}

float Notification_Progress(float current, float first, float last, string direction)
{
	if (first == last)
		return 1.0;
	float fPos = (current - first) / (last - first);
	if (fPos <= 0.0)
		return 0.0;
	if (fPos >= 1.0)
		return 1.0;
	if (direction == "right")
		return 1.0 - pow(1.0 - fPos, 0.5);
	if (direction == "left")
	{
		if (fPos < 0.7)
			return 0.7 * pow(fPos / 0.7, 1.0 / 3.0);
		return 1.0 - 0.3 * pow((1.0 - fPos) / 0.3, 1.0 / 3.0);
	}
	if (fPos < 0.5)
		return pow(fPos / 4.0, 1.0 / 3.0);
	return 1.0 - pow((1.0 - fPos) / 4.0, 1.0 / 3.0);
}

void Notification_ApplyPosition(aref arGroup)
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	// храним дробные координаты, округляем только для отрисовки
	int x1 = sti(arGroup.pos.x1);
	int x2 = sti(arGroup.pos.x2);
	int y1 = sti(arGroup.pos.y1);
	int y2 = sti(arGroup.pos.y2);
	arGroup.images.back.pos = GetPosString(x1, y1, x2, y2);
	int x = x2 - (NOTES_ICON_OFFSET * fHtRatio) - (NOTES_ICON_WIDTH * fHtRatio) - (NOTES_TEXT_OFFSET_R * fHtRatio);
	int y = y1 + (y2 - y1) / 4;
	arGroup.texts.note.pos = GetXYString(x, y);
	x2 -= (NOTES_ICON_OFFSET * fHtRatio);
	x1 = x2 - (NOTES_ICON_WIDTH * fHtRatio);
	y1 = (y1 + y2) / 2 - (NOTES_ICON_HEIGHT * fHtRatio) / 2;
	y2 = y1 + (NOTES_ICON_HEIGHT * fHtRatio);
	arGroup.images.icon.pos = GetPosString(x1, y1, x2, y2);
}

void Notification_Launch(int idx)
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	int iTop = Notification_GetTop();
	string sGroupName = "note_" + idx;
	aref arGroup = touchattr(NotificationsNew.pool_active.groups.(sGroupName));
	int textWidth = GetStringWidth(arGroup.texts.note.text, NOTES_TEXT_FONT, (NOTES_TEXT_SCALE * fHtRatio));
	float x2 = int(showWindow.right) + 5 + (NOTES_WIDTH * fHtRatio);
	float y1 = iTop + idx * ((NOTES_HEIGHT * fHtRatio) + NOTES_OFFSET_Y);
	// дополнительное уведомление въезжает сразу в освобождающийся нижний слот
	if (idx == NOTES_MAXIMUM)
		y1 -= (NOTES_HEIGHT * fHtRatio) + NOTES_OFFSET_Y;
	arGroup.start.x2 = x2;
	arGroup.finish.x2 = int(showWindow.right) + 5;
	arGroup.start.y1 = y1;
	arGroup.finish.y1 = y1;
	if (NotificationsNew.refreshing$bool(false) && idx > 0 && idx < NOTES_MAXIMUM)
	{
		arGroup.finish.y1 = y1 - (NOTES_HEIGHT * fHtRatio) - NOTES_OFFSET_Y;
		// присоединяемся к текущей фазе общего вертикального движения
		aref head = touchattr(NotificationsNew.pool_active.groups.note_0);
		float progress = Notification_Progress(stf(head.pos.x2), stf(head.start.x2), stf(head.finish.x2), "right");
		y1 -= ((NOTES_HEIGHT * fHtRatio) + NOTES_OFFSET_Y) * Notification_Ease(progress, "up");
	}
	arGroup.pos.x1 = x2 - (NOTES_ICON_OFFSET * fHtRatio) - (NOTES_ICON_WIDTH * fHtRatio) - (NOTES_TEXT_OFFSET_R * fHtRatio) - textWidth - (NOTES_TEXT_OFFSET_L * fHtRatio);
	arGroup.pos.x2 = x2;
	arGroup.pos.y1 = y1;
	arGroup.pos.y2 = y1 + (NOTES_HEIGHT * fHtRatio);
	arGroup.lifetime = NOTES_LIFETIME;
	arGroup.new = true;
	arGroup.visible = true;
	Notification_ApplyPosition(arGroup);
}

void Notifications_StartRefresh()
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	int iTop = Notification_GetTop();
	NotificationsNew.refreshing = true;
	int notesNum = sti(NotificationsNew.pool_active.notes);
	for (int i = 0; i < notesNum; i++)
	{
		string name = "note_" + i;
		aref group = touchattr(NotificationsNew.pool_active.groups.(name));
		if (i == 0)
		{
			group.new = false;
			group.start.x2 = group.pos.x2;
			group.finish.x2 = int(showWindow.right) + 5 + (NOTES_WIDTH * fHtRatio);
		}
		else
		{
			group.start.y1 = group.pos.y1;
			group.finish.y1 = iTop + (i - 1) * ((NOTES_HEIGHT * fHtRatio) + NOTES_OFFSET_Y);
		}
	}
	aref pending = touchattr(NotificationsNew.pool_ext);
	if (@pending > 0 && notesNum == NOTES_MAXIMUM)
	{
		aref first = GetAttributeN(pending, 0);
		string sNote = "note_" + NOTES_MAXIMUM;
		aref incoming = touchattr(NotificationsNew.pool_active.groups.(sNote));
		incoming.texts.note.text = first.text;
		incoming.images.icon.group = first.group$string(NOTES_ICON_GROUP);
		incoming.images.icon.picture = first.icon;
		string firstName = GetAttributeName(first);
		DeleteAttribute(pending, firstName);
		NotificationsNew.pool_active.notes = string(NOTES_MAXIMUM + 1);
		Notification_Launch(NOTES_MAXIMUM);
	}
}

void Notifications_FinishRefresh()
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	int iTop = Notification_GetTop();
	int notesNum = sti(NotificationsNew.pool_active.notes);
	for (int i = 0; i < notesNum - 1; i++)
	{
		string targetName = "note_" + i;
		string sourceName = "note_" + (i + 1);
		aref target = touchattr(NotificationsNew.pool_active.groups.(targetName));
		aref source = touchattr(NotificationsNew.pool_active.groups.(sourceName));
		// Корни зарегистрированных групп сохраняются. Переносим только состояние.
		target.texts.note.text = source.texts.note.text;
		target.images.icon.group = source.images.icon.group$string(NOTES_ICON_GROUP);
		target.images.icon.picture = source.images.icon.picture;
		target.lifetime = source.lifetime;
		target.new = source.new;
		target.visible = true;
		target.pos.x1 = source.pos.x1;
		target.pos.x2 = source.pos.x2;
		float y1 = iTop + i * ((NOTES_HEIGHT * fHtRatio) + NOTES_OFFSET_Y);
		target.pos.y1 = y1;
		target.pos.y2 = y1 + (NOTES_HEIGHT * fHtRatio);
		target.start.x2 = source.start.x2;
		target.finish.x2 = source.finish.x2;
		target.start.y1 = y1;
		target.finish.y1 = y1;
		Notification_ApplyPosition(target);
	}
	string lastName = "note_" + (notesNum - 1);
	aref last = touchattr(NotificationsNew.pool_active.groups.(lastName));
	last.visible = false;
	last.new = false;
	NotificationsNew.pool_active.notes = notesNum - 1;
	NotificationsNew.refreshing = false;
	NotificationsNew.cooldown = NOTES_COOLDOWN;
}

void Notifications_Update()
{
	aref arPool = touchattr(NotificationsNew.pool_active.groups);
	int notesNum = sti(NotificationsNew.pool_active.notes);
	if (notesNum == 0)
	{
		DelEventHandler("frame", "Notifications_Update");
		return;
	}
	// Keep positions, lifetime and cooldown while xinterface is open.
	if (InterfaceStates.Launched$bool(false)) return;
	Notifications_Resize();
	float dltTime = 0.001 * GetDeltaTime();
	bool bRefreshing = NotificationsNew.refreshing$bool(false);
	int i;
	string sGroupName;
	aref arGroup;
	if (bRefreshing)
	{
		for (i = 0; i < notesNum; i++)
		{
			sGroupName = "note_" + i;
			makearef(arGroup, arPool.(sGroupName));
			if (i == 0)
				Notification_Move(arGroup, "right", dltTime);
			else if (i < NOTES_MAXIMUM)
				Notification_Move(arGroup, "up", dltTime);
		}
	}
	else NotificationsNew.cooldown = stf(NotificationsNew.cooldown) - dltTime;

	// въезд не зависит от общего сдвига
	for (i = 0; i < notesNum; i++)
	{
		sGroupName = "note_" + i;
		makearef(arGroup, arPool.(sGroupName));
		if (arGroup.new$bool(false))
			Notification_Move(arGroup, "left", dltTime);
		Notification_ApplyPosition(arGroup);
	}
	for (i = 0; i < notesNum; i++)
	{
		sGroupName = "note_" + i;
		makearef(arGroup, arPool.(sGroupName));
		arGroup.lifetime = stf(arGroup.lifetime) - dltTime;
	}
	if (bRefreshing)
	{
		if (stf(arPool.note_0.pos.x2) >= stf(arPool.note_0.finish.x2))
			Notifications_FinishRefresh();
	}
	else if (stf(NotificationsNew.cooldown) <= 0.0 && stf(arPool.note_0.lifetime) <= 0.0 && !sti(arPool.note_0.new))
		Notifications_StartRefresh();
}

void Notification_Move(aref arGroup, string direction, float dltTime)
{
	float current = stf(arGroup.pos.x2);
	float first = stf(arGroup.start.x2);
	float last = stf(arGroup.finish.x2);
	if (direction == "up")
	{
		current = stf(arGroup.pos.y1);
		first = stf(arGroup.start.y1);
		last = stf(arGroup.finish.y1);
	}
	float progress = Notification_Progress(current, first, last, direction);
	progress += dltTime / NOTES_MOVE_TIME;
	if (progress > 1.0)
		progress = 1.0;
	float next = first + (last - first) * Notification_Ease(progress, direction);
	if (progress >= 1.0)
		next = last;
	float delta = next - current;
	if (direction == "up")
	{
		arGroup.pos.y1 = next;
		arGroup.pos.y2 = stf(arGroup.pos.y2) + delta;
	}
	else
	{
		arGroup.pos.x2 = next;
		arGroup.pos.x1 = stf(arGroup.pos.x1) + delta;
		if (direction == "left" && progress >= 1.0)
			arGroup.new = false;
	}
}

void Notifications_Resize()
{
	float fHtRatio = float(showWindow.hudHeight) / iHudScale;
	float right = int(showWindow.right);
	float top = float(showWindow.hudTop);
	float oldRatio = NotificationsNew.layout.ratio$float(1.0);
	float oldRight = NotificationsNew.layout.right$float(right);
	float oldTop = NotificationsNew.layout.top$float(0.0);
	if (CheckAttribute(&NotificationsNew, "layout.ratio") && oldRatio == fHtRatio && oldRight == right && oldTop == top)
		return;
	float factor = fHtRatio / oldRatio;
	for (int i = 0; i < NOTES_MAXIMUM + 1; i++)
	{
		string name = "note_" + i;
		aref group = touchattr(NotificationsNew.pool_active.groups.(name));
		group.texts.note.scale = NOTES_TEXT_SCALE * fHtRatio;
		if (!CheckAttribute(group, "pos.x2"))
			continue;
		group.pos.x1 = right + (stf(group.pos.x1) - oldRight) * factor;
		group.pos.x2 = right + (stf(group.pos.x2) - oldRight) * factor;
		group.pos.y1 = top + (stf(group.pos.y1) - oldTop) * factor;
		group.pos.y2 = top + (stf(group.pos.y2) - oldTop) * factor;
		group.start.x2 = right + (stf(group.start.x2) - oldRight) * factor;
		group.finish.x2 = right + (stf(group.finish.x2) - oldRight) * factor;
		group.start.y1 = top + (stf(group.start.y1) - oldTop) * factor;
		group.finish.y1 = top + (stf(group.finish.y1) - oldTop) * factor;
		Notification_ApplyPosition(group);
	}
	NotificationsNew.layout.ratio = fHtRatio;
	NotificationsNew.layout.right = right;
	NotificationsNew.layout.top = top;
}

int Notification_GetTop()
{
	int iTop = int(showWindow.hudHeight);
	float fTop = float(iTop) / iHudScale;
	if (IsEntity(&worldMap))
		fTop *= NOTES_TOP_MAP;
	else if (bSeaActive && !bAbordageStarted)
		fTop *= (iCompassPos ? NOTES_TOP_SEA_BOTTOM : NOTES_TOP_SEA_TOP);
	else
		fTop *= NOTES_TOP_LAND;
	return int(float(showWindow.hudTop) + fTop * iTop);
}
