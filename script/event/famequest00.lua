do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function TurnToUnit(unit, target) -- lines 1001-1031
    local1.x1, local1.y, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y, local1.z2 = GetUnitPos(target)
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

  local function MoveCameraToUnit(unit, duration) -- lines 1037-1041
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1045-1057
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1061-1067
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  DispExtraCharacter(false)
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
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  WaitCameraDist()
  LoadMesData("mes_famequest01.msg")
  OnGameFlag(4000)
  local1.VISERUK = LoadUnit(3, 5, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  EventCameraMode()
  SetUnitDir(0, 3)
  SetUnitDir(local1.VISERUK, 1)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.VISERUK, 0.7)
  SetUnitPos(0, 0.2, 0.0078, 0.6)
  SetUnitPos(local1.VISERUK, -0.04, 0.0078, 0.3)
  SetCameraPos(-0.04, 0.0078, -1.5)
  Fadein(true, false, 30)
  MoveCameraBetween(0, local1.VISERUK, 150)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  WaitMoveUnit(0)
  SetUnitPos(0, 0.45, 0.0078, 1.38)
  UnloadUnit(local1.VISERUK)
  UnloadMesData()
  ClearTalkInfo()
  OffGameFlag(4000)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  HideParty(1, false)
  HideParty(2, false)
  OnGameFlag(332)
  OnGameFlag(336)
  SetMainQuestID(46)
  DispExtraCharacter(true)
  ChangeMap(5, 0, 0)
  Fadein(true, true, 30)
  WaitFade()
end
