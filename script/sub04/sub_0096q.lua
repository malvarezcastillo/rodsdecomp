Fadeout(true, true, 0, 60)
WaitFade()
StopBgm(120)
WaitFrame(60)
PlayBgm(13)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1013-1017
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1021-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1037-1043
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1047-1077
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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  local1.SOL = SearchUnitID(20, 36)
  SetUnitDisp(local1.SOL, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SOL)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.SOL)
  SetUnitDir(0, 3)
  SetUnitDir(local1.SOL, 1)
  EventCameraMode()
  LoadMesData("s0096q.msg")
  MoveCameraBetween(0, local1.SOL, 1)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.4)
  local1.ITEM_TYPE = 14
  local1.INDEX = 59
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(14, 59, 1)
    PlaySe(4, 127)
    SetMes(1)
    WaitTime(0.5)
    WaitTime(0.4)
    SetMes(2)
    WaitTime(0.5)
    OnGameFlag(1649)
  else
    SetMes(3)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  if CheckGameFlag(1649) == true then
    UnloadUnit(local1.SOL)
  end
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OnGameFlag(1644)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  Fadein(true, true, 60)
  WaitFade()
end
