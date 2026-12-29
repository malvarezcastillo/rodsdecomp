SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1005-1009
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1013-1025
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1029-1035
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1039-1069
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  if CheckGameFlag(422) == true then
    ChangeMap(7, 0, 0)
  else
    ChangeMap(6, 0, 0)
  end
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  if SearchUnitID(20, GetGuildKafra()) ~= -1 then
    UnloadUnit(SearchUnitID(20, GetGuildKafra()))
  end
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(1, 19)
  local1.LICIRU = LoadUnit(4, 19)
  local1.SKOLL = LoadUnit(20, 62)
  local1.x, local1.y, local1.z = -0.5, 0.0078, 0.2
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.HEROINE, local1.x + 0.25, local1.y, local1.z - 0.2)
  SetUnitPos(local1.LICIRU, local1.x - 0.1, local1.y, local1.z + 0.3)
  SetUnitPos(local1.SKOLL, 0.65, 0.0078, 1.7)
  SetUnitDir(0, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.SKOLL, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("スコル ", "Skal　", "Skal　", local1.SKOLL)
  SetUnitAlpha(local1.SKOLL, 0, 0.01)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  CharCameraMode(local1.SKOLL)
  LoadMesData("s0097e.msg")
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(13)
  SetBgmVolume(100, 1)
  WaitTime(1)
  PlaySe(50, 127)
  WaitTime(0.5)
  SetBgmVolume(127, 10)
  SetUnitAlpha(local1.SKOLL, 1, 1.2)
  WaitUnitAlpha(local1.SKOLL)
  SetMes(22)
  WaitTime(0.5)
  MoveUnit(local1.SKOLL, local1.x + 0.4, local1.y, local1.z + 0.4)
  WaitMoveUnit(local1.SKOLL)
  SetCameraToUnit(local1.SKOLL)
  WaitFrame(1)
  MoveCameraBetween(local1.SKOLL, 0, 45)
  WaitMoveCamera()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(4)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(5)
    WaitTime(0.5)
    SetUnitDir(0, 0)
    StartAutoEmotion(0, 5, 0.8)
    PlaySe(55)
    WaitTime(0.8)
    SetMes(6)
    WaitTime(0.5)
    StartEmotion(local1.LICIRU, 23)
    PlaySe(536)
    SetUnitDir(local1.LICIRU, 2)
    SetMes(7)
    WaitTime(0.5)
    EndEmotion(local1.LICIRU)
    StartAutoEmotion(0, 36, 1)
    PlaySe(55)
    WaitTime(1)
    SetMes(8)
    WaitTime(0.5)
    SetUnitDir(0, 1)
    SetMes(9)
    WaitTime(0.5)
    StartAutoEmotion(local1.SKOLL, 2, 1)
    WaitTime(1)
    SetMes(10)
    WaitTime(0.5)
    SetUnitDir(0, 2)
    SetMes(11)
    WaitTime(0.5)
    SetUnitDir(local1.HEROINE, 0)
    StartAutoEmotion(local1.HEROINE, 1, 1)
    PlaySe(54)
    WaitTime(1)
    SetMes(12)
    WaitTime(0.5)
    StartAutoEmotion(local1.LICIRU, 7, 1)
    PlaySe(41)
    WaitTime(1)
    SetMes(13)
    WaitTime(0.5)
    SetUnitDir(0, 0)
    StartAutoEmotion(0, 5, 0.8)
    PlaySe(55)
    WaitTime(0.8)
    SetMes(14)
    WaitTime(0.5)
    SetMes(15)
    WaitTime(0.5)
    SetMes(16)
    WaitTime(0.5)
    SetMes(17)
    WaitTime(0.5)
    SetUnitDir(0, 1)
    SetMes(18)
    WaitTime(0.5)
    OnGameFlag(1651)
    SetQuestID(97)
    SetQuestTown(5)
  else
    SetMes(19)
    WaitTime(0.5)
    TurnToUnit(local1.LICIRU, 0)
    StartAutoEmotion(local1.LICIRU, 19, 1)
    PlaySe(52)
    WaitTime(1)
    SetMes(20)
    WaitTime(0.5)
    SetMes(21)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.SKOLL)
  UnloadMesData()
  ClearTalkInfo()
  OnGameFlag(1650)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  if CheckGameFlag(422) == true then
    ChangeMap(7, 0, 0)
  else
    ChangeMap(6, 0, 0)
  end
  Fadein(true, true, 60)
  WaitFade()
end
