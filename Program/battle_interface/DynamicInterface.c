// кастомной группе можно задать несколько хостов через сумму
#define UI_GROUP_LAND 1		// сухопутный интерфейс
#define UI_GROUP_SEA 2		// морской интерфейс
#define UI_GROUP_WM 4		// интерфейс глобалки
#define UI_GROUP_LOG 8		// специальный хост, существующий во всех трёх режимах игры, а также во время активного xinterface
// кастомной группе можно задать один из двух форматов обновления
#define UI_GROUP_REQUEST 0	// обновление по запросу
#define UI_GROUP_FRAME 1	// обновление каждый кадр

object objDynamicInterfaceService;

void UIGroup_Init()
{
    if(IsEntity(&objDynamicInterfaceService)) return;
    CreateEntity(&objDynamicInterfaceService, "DynamicInterfaceService");
}

// регистрация группы подхватывает атрибут root в качестве корня группы для работы динамического интерфейса из кастомных объектов
bool UIGroup_Register(string name, aref root, int targets, int mode)
{
    UIGroup_Init();
    return SendMessage(&objDynamicInterfaceService, "lsall", UI_GROUP_REGISTER, name, root, targets, mode) != 0;
}

bool UIGroup_IsRegistered(string name)
{
    if(!IsEntity(&objDynamicInterfaceService)) return false;
    return SendMessage(&objDynamicInterfaceService, "ls", UI_GROUP_EXISTS, name) != 0;
}

// запросить обновление группы
void UIGroup_RequestRefresh(string name)
{
    if(IsEntity(&objDynamicInterfaceService))
        SendMessage(&objDynamicInterfaceService, "ls", UI_GROUP_REFRESH, name);
}

void UIGroup_Unregister(string name)
{
    if(IsEntity(&objDynamicInterfaceService))
        SendMessage(&objDynamicInterfaceService, "ls", UI_GROUP_REMOVE, name);
}

// Координаты и масштаб для базы 1920x1080; область центрируется с сохранением пропорций.
// align: left, center или right.
// fadeIn/fadeOut в секундах; fadeOut запускается вызовом HideDynamicText.
bool ShowDynamicText(string id, string text, string font, float scale, int color, int x, int y, string align, int layer, float fadeIn = 0.0, float fadeOut = 0.0)
{
	float screenWidth = showWindow.width$float(0.0);
	float screenHeight = showWindow.height$float(0.0);
	if (screenWidth <= 0.0 || screenHeight <= 0.0) return false;

	float screenScale = screenWidth / 1920.0;
	if (screenHeight / 1080.0 < screenScale) screenScale = screenHeight / 1080.0;
	int screenX = int((screenWidth - 1920.0 * screenScale) / 2.0 + x * screenScale);
	int screenY = int((screenHeight - 1080.0 * screenScale) / 2.0 + y * screenScale);
	string groupName = "screen_text_" + id;
	aref group = touchattr(objDynamicInterfaceService.screenText.(groupName));
	group.visible = true;
	group.layer = layer;
	aref label = touchattr(group.texts.label);
	label.text = text;
	label.font = font;
	label.scale = scale * screenScale;
	label.color = color;
	label.pos = string(screenX) + "," + string(screenY);
	label.align = align;
	group.fadeOut = fadeOut;
	DeleteAttribute(group, "fade");
	if (fadeIn > 0.0)
	{
		group.fade.from = 0;
		group.fade.to = (color >> 24) & 255;
		group.fade.color = color;
		group.fade.elapsed = 0.0;
		group.fade.duration = fadeIn;
		group.fade.remove = false;
		label.color = SetAlphaIntoColor(color, 0);
	}
	if (!UIGroup_IsRegistered(groupName))
	{
		if (!UIGroup_Register(groupName, group, UI_GROUP_LOG, UI_GROUP_REQUEST))
		{
			DeleteAttribute(&objDynamicInterfaceService, "screenText." + groupName);
			return false;
		}
	}
	UIGroup_RequestRefresh(groupName);
	if (fadeIn > 0.0) SetEventHandler("frame", "DynamicText_UpdateFade", 0);
	return true;
}

// Отрицательное значение использует fadeOut, заданный при показе; 0 скрывает сразу.
void HideDynamicText(string id, float fadeOut = -1.0)
{
	string groupName = "screen_text_" + id;
	if ("screenText." + groupName !in objDynamicInterfaceService) return;
	aref group = touchattr(objDynamicInterfaceService.screenText.(groupName));
	if (fadeOut < 0.0) fadeOut = group.fadeOut$float(0.0);
	if (fadeOut > 0.0)
	{
		// Повторное скрытие не перезапускает уже идущее исчезновение.
		if (group.fade.remove$bool(false)) return;
		int color = group.texts.label.color$int(0);
		group.fade.from = (color >> 24) & 255;
		group.fade.to = 0;
		group.fade.color = color;
		group.fade.elapsed = 0.0;
		group.fade.duration = fadeOut;
		group.fade.remove = true;
		SetEventHandler("frame", "DynamicText_UpdateFade", 0);
		return;
	}
	UIGroup_Unregister(groupName);
	DeleteAttribute(&objDynamicInterfaceService, "screenText." + groupName);
}

void DynamicText_UpdateFade()
{
	bool active = false;
	object finished;
	float delta = GetDeltaTime() * 0.001;
	aref groups = touchattr(objDynamicInterfaceService.screenText);
	for (aref group: groups)
	{
		if ("fade" !in group) continue;
		float elapsed = group.fade.elapsed$float(0.0) + delta;
		float duration = group.fade.duration$float(0.0);
		float progress = 1.0;
		if (duration > 0.0) progress = elapsed / duration;
		if (progress > 1.0) progress = 1.0;
		int fromAlpha = group.fade.from$int(0);
		int toAlpha = group.fade.to$int(0);
		int alpha = int(fromAlpha + (toAlpha - fromAlpha) * progress);
		group.texts.label.color = SetAlphaIntoColor(group.fade.color$int(0), alpha);
		string groupName = nameattr(group);
		UIGroup_RequestRefresh(groupName);
		if (progress >= 1.0)
		{
			if (group.fade.remove$bool(false)) finished.(groupName) = true;
			DeleteAttribute(group, "fade");
		}
		else
		{
			group.fade.elapsed = elapsed;
			active = true;
		}
	}
	// Удаляем группы после обхода, чтобы не менять перебираемую коллекцию.
	for (aref entry: finished)
	{
		string finishedName = nameattr(entry);
		UIGroup_Unregister(finishedName);
		DeleteAttribute(&objDynamicInterfaceService, "screenText." + finishedName);
	}
	if (!active) DelEventHandler("frame", "DynamicText_UpdateFade");
}
