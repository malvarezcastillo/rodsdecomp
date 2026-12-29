do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 993-995
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 997-1003
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1005-1008
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1010-1029
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  ChangeMap(6, 0, 0)
  EventCameraMode()
  HideParty(0, true)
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
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0601.msg")
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(1, 19, 0)
  local1.GAILS = LoadUnit(20, 46)
  if CheckGameFlag(2033) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1, 0)
  elseif CheckGameFlag(2034) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1, 0)
  elseif CheckGameFlag(2035) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1, 0)
  elseif CheckGameFlag(2036) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1, 0)
  elseif CheckGameFlag(2037) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1, 0)
  elseif CheckGameFlag(2038) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1, 0)
  elseif CheckGameFlag(2039) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1, 0)
  elseif CheckGameFlag(2040) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1, 0)
  elseif CheckGameFlag(2041) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1, 0)
  elseif CheckGameFlag(2042) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1, 0)
  elseif CheckGameFlag(2043) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1, 0)
  elseif CheckGameFlag(2044) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1, 0)
  elseif CheckGameFlag(2045) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1, 0)
  elseif CheckGameFlag(2046) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1, 0)
  elseif CheckGameFlag(2047) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1, 0)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1, 0)
  end
  if CheckGameFlag(2048) == true then
    local1.RUCIFY = LoadUnit(21, 1, 0, 5, 0)
  else
    local1.RUCIFY = LoadUnit(21, 8, 0, 5, 0)
  end
  if CheckGameFlag(2050) == true then
    local1.LICIRU = LoadUnit(21, 19, 28, 15, 0)
  else
    local1.LICIRU = LoadUnit(21, 26, 28, 15, 0)
  end
  SetUnitPos(local1.UNITHERO, 0.00293, 0.007812, 1.114502)
  SetUnitPos(local1.HEROINE, -0.249053, 0.007812, 0.919385)
  SetUnitPos(local1.GAILS, -0.11792, 0.006592, 0.755127)
  SetUnitPos(local1.RUCIFY, 0.253906, 0.007812, 0.895752)
  SetUnitPos(local1.LICIRU, 0.324219, 0.007812, 1.205566)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.GAILS, 1)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  MoveCameraToUnit(local1.UNITHERO, 1)
  WaitCameraDist()
  Fadein(true, false, 30)
  WaitFade()
  SetUnitDir(local1.UNITHERO, 3)
  SetMes(41)
  WaitTime(0.5)
  MoveCameraBetween(local1.UNITHERO, local1.HEROINE, 15)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.GAILS, 1)
  StartEmotion(local1.HEROINE, 0, 96, true)
  SetMes(42)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  SetMes(43)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.2)
  SetMes(45)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 10)
  WaitTime(1.5)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(47)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  PlaySe(42)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.GAILS)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  DispExtraCharacter(true)
  UnloadMesData()
  OffGameFlag(4000)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  ChangeScript("/script/event/evt_0809.lbn")
  return
end
