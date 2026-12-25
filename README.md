# ModeratedCourg

Свой **Win64 (x64) internal DLL** для **Garry's Mod x64** (Windows): меню, аим, триггер, бхоп и WH/ESP. Написан с нуля, без чужого кода, на проверенных интерфейсах/оффсетах GMod x64.

## Состав

- **Меню** (ImGui, `INSERT`) — вкладки `AIMBOT`, `VISUALS`, `MISC`, `CONFIG`; автосохранение `ModeratedCourg\config.ini`.
- **Aimbot** (FOV по экрану, smooth/silent, aim on key), **Triggerbot** (радиус + задержка).
- **ESP / WH** (бокс, имя, здоровье, дистанция) через матрицу `world_to_pixels` из `IVRenderView::GetMatricesForView`.
- **Bunny Hop**, **No Visual Recoil / No Recoil**.
- Быстрые клавиши: `F1` бхоп, `F2` аим, `F3` ESP, `INSERT` меню, `F11` выгрузка.

## Проверенные данные GMod x64

- Интерфейсы: `VClient017`, `VEngineClient015`, `VClientEntityList003`, `VGUI_Panel009`, `VEngineVGui001`, `VEngineRenderView014`.
- vtable: `CreateMove = 21`, `PaintTraverse = 41`, `SetViewAngles = 20`, `GetMatricesForView = 50`, `GetViewSetup = 13`.
- `CInput` и `IViewRender` ищутся по паттернам из публичной GMod x64 SDK; `Present` — по паттерну в `gameoverlayrenderer64.dll`.
- Оффсеты сущностей (`m_vecOrigin = 0x428`, `m_iHealth = 0xC8`, `m_fFlags = 0x440`, `m_vecPunchAngle = 0x2A08` и др.) заданы по умолчанию и при желании переопределяются в `ModeratedCourg\offsets.ini`.

## Сборка

VS2022 (`v143`, C++20, x64): `ModeratedCourg.sln` → Build Release|x64 → `bin\ModeratedCourg.dll`. Сборка проверяется в GitHub Actions.

## Запуск

1. Убедись, что установлены файлы игры (`steam://validate/4000`) и включена **x86-64 бета** GMod (иначе `gmod.exe` будет 32-битным и DLL не загрузится).
2. Ввести `ModeratedCourg.dll` в `gmod.exe` через Process Hacker 2: ПКМ → Miscellaneous → Inject DLL.
3. `INSERT` — открыть меню. Статус инициализации ищется в `<папка с gmod.exe>\ModeratedCourg\load.log`.
